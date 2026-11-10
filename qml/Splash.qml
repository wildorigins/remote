import QtQuick
import WildOS.UI as UI

// Remote's loading splash (board 12.5, LoSplash.dc), shown while the home
// window loads in the background. LoadingSplash keeps it hidden if that takes
// under a third of a second.
UI.LoadingSplash {
    appName: qsTr("Remote")
    iconSource: "qrc:/qt/qml/WildOS/Remote/data/org.wildos.remote.svg"
    accent: "#ffc25a"
    accentDeep: "#e2700f"
    status: qsTr("Opening your hosts")
    noteStart: qsTr("Terminal and remote desktop in one")
    noteEnd: qsTr("No cloud sync")
}
