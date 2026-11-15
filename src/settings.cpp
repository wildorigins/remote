#include "settings.h"

#include <KConfigGroup>
#include <QDir>
#include <QFileInfo>
#include <QFontDatabase>
#include <QSettings>

#include <algorithm>

namespace
{
QString ownScheme()
{
    const QString installed = QStringLiteral(WILDOS_REMOTE_DATADIR "/Remote.colorscheme");
    return QFileInfo::exists(installed) ? installed : QStringLiteral(WILDOS_REMOTE_SOURCEDIR "/Remote.colorscheme");
}

// One of the schemes Terminal ships, where Terminal installs them beside
// Remote's own data; empty when Terminal is not installed.
QString terminalScheme(const QString &id)
{
    if (id.isEmpty() || id.contains(QLatin1Char('/'))) {
        return {};
    }
    const QString path = QDir::cleanPath(QStringLiteral(WILDOS_REMOTE_DATADIR "/../wildos-terminal/schemes/") + id + QStringLiteral(".colorscheme"));
    return QFileInfo::exists(path) ? path : QString();
}

QColor schemeColour(const QString &path, const QString &group, const QColor &fallback)
{
    QSettings file(path, QSettings::IniFormat);
    const QStringList parts = file.value(group + QStringLiteral("/Color")).toStringList();
    if (parts.size() < 3) {
        return fallback;
    }
    return QColor(parts[0].toInt(), parts[1].toInt(), parts[2].toInt());
}

QFont ownFont()
{
    // The boards' JetBrains Mono, at the size Remote has always opened with.
    QFont font(QStringLiteral("JetBrains Mono"));
    if (!QFontDatabase::families().contains(font.family())) {
        font = QFontDatabase::systemFont(QFontDatabase::FixedFont);
    }
    font.setPointSizeF(10.5);
    font.setStyleHint(QFont::Monospace);
    return font;
}
}

RemoteSettings *RemoteSettings::instance()
{
    static RemoteSettings *settings = new RemoteSettings;
    return settings;
}

RemoteSettings *RemoteSettings::create(QQmlEngine *, QJSEngine *)
{
    RemoteSettings *settings = instance();
    QJSEngine::setObjectOwnership(settings, QJSEngine::CppOwnership);
    return settings;
}

RemoteSettings::RemoteSettings(QObject *parent)
    : QObject(parent)
    , m_terminal(KSharedConfig::openConfig(QStringLiteral("wildosterminalrc")))
{
    readTerminal();
    // Terminal announces each change it saves, so open tabs here follow at
    // once, as Terminal's own do.
    m_watcher = KConfigWatcher::create(m_terminal);
    connect(m_watcher.data(), &KConfigWatcher::configChanged, this, &RemoteSettings::readTerminal);
}

void RemoteSettings::readTerminal()
{
    m_terminal->reparseConfiguration();
    const KConfigGroup g(m_terminal, QStringLiteral("General"));

    m_schemePath = ownScheme();
    if (g.hasKey("ColourScheme")) {
        const QString chosen = terminalScheme(g.readEntry("ColourScheme", QString()));
        if (!chosen.isEmpty()) {
            m_schemePath = chosen;
        }
    }
    m_background = schemeColour(m_schemePath, QStringLiteral("Background"), QColor(18, 19, 23));
    m_foreground = schemeColour(m_schemePath, QStringLiteral("Foreground"), QColor(215, 222, 239));

    m_font = ownFont();
    const QString family = g.readEntry("FontFamily", QString());
    if (!family.isEmpty()) {
        m_font.setFamily(family);
    }
    if (g.hasKey("FontSize")) {
        m_font.setPointSize(std::clamp(g.readEntry("FontSize", 11), 6, 40));
    }

    m_cursorShape = g.readEntry("CursorShape", QStringLiteral("block"));
    m_cursorBlink = g.readEntry("CursorBlink", true);
    m_boldBright = g.readEntry("BoldBright", true);
    m_scrollback = g.readEntry("Scrollback", 10000);
    m_copyOnSelect = g.readEntry("CopyOnSelect", true);
    m_pasteOnRightClick = g.readEntry("PasteOnRightClick", false);
    // Left alone, Remote pastes with Ctrl+V and keeps Ctrl+C for stopping a
    // command. Terminal's switch, once set either way, decides both.
    m_ctrlPastes = g.readEntry("CtrlCopyPaste", true);
    m_ctrlCopies = g.readEntry("CtrlCopyPaste", false);
    m_warnMultilinePaste = g.readEntry("WarnMultilinePaste", false);

    Q_EMIT terminalChanged();
}
