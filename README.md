<p align="center"><img src="docs/images/hero.png" alt="Remote, part of Wild OS" width="100%"></p>

# Remote

Remote connects to other computers from the Linux desktop. Windows PCs and servers open over Remote Desktop, and servers open over SSH in a terminal with their files beside it. Both live in one host list.

It is one of [Wild OS](https://wildos.io)'s own apps. It comes installed, and if you remove it you can put it back from the Wild OS Store.

- Website: [wildos.io](https://wildos.io)
- Wild OS source: [github.com/wildorigins/wildos](https://github.com/wildorigins/wildos)
- Licence: GPL-3.0-or-later

## What it does

**One list for every machine.** Desktops and terminals sit together, sorted into groups, with favourites and a search box that also takes `ssh user@host` typed straight in.

**Remote Desktop.** In a window, full screen or across all your monitors, drawn by the same engine Wild OS uses for Windows mode.

**SSH terminal.** Tabs, two terminals side by side, suggestions from your own history and saved snippets.

**Files.** This PC's folder and the server's side by side, copying over SFTP on the connection the terminal already has.

**Keychain.** Your SSH keys in one place: make one, import one, send its public half to a server, and see which hosts use it.

**Nothing leaves your PC.** Hosts, keys, snippets and history are kept on this PC only. There is no account and no sync. Passwords go in your keyring, and only if you tick the box.

## Hosts

<p align="center"><img src="docs/images/hosts.webp" alt="Remote's host list, with servers and desktops in groups" width="100%"></p>

Each host is a card with its name, address, kind and a note of your own such as "Ubuntu 24.04". A host is either a **Desktop** (Remote Desktop, port 3389 unless you say otherwise) or a **Terminal** (SSH, port 22 unless you say otherwise).

## Terminal

<p align="center"><img src="docs/images/terminal.webp" alt="A terminal tab with suggestions under the cursor and the snippets panel" width="100%"></p>

- **Tabs**, each with its own colour if you want one, plus a tab for a shell on this PC.
- **Split** a tab into two terminals side by side.
- **Suggestions** appear under the cursor from that host's own history. Tab accepts, and typing on ignores them.
- **Snippets** are commands you save with a name. One can be run in every open tab at once, and Remote asks first because the tabs may be on different servers.
- **Paste check.** Pasting several lines asks first, because each line may run as soon as it lands.
- **Links** open with a click, including ones a program has broken across rows.
- **Port forwarding.** A port on the server, or on a machine the server can reach, answers on this PC while that host's terminal is open. Only programs on this PC can use it.
- **Keep idle connections open.** Remote checks in with the server every 30 seconds so a router or firewall does not drop a tab you have left alone.
- **Reconnect** from the tab when a connection ends, with what ssh said still on screen.

The terminal follows the colours, font, cursor and copy and paste habits you set in Wild OS's Terminal app.

History is careful about passwords. A line only counts as history once the terminal has shown it back, so whatever you type at a password prompt is never kept.

## Files

<p align="center"><img src="docs/images/files.webp" alt="Copying files from this PC to a server" width="100%"></p>

A host's tab can show its files instead of its terminal: this PC on one side, the server on the other, with the copies in progress underneath. Folders copy with everything in them. Double-click a file on the server to open it, and saving uploads it back.

It uses SFTP over the terminal's own connection, so there is no second sign-in.

## Remote Desktop

<p align="center"><img src="docs/images/session.webp" alt="A full-screen remote desktop with the toolbar open" width="100%"></p>

- **Window, full screen or all monitors**, with resolution matched to your screen or set by hand, and scaling.
- **A toolbar** at the top edge with Keys, Clipboard, Sharing, Displays, Window, Minimise and Disconnect.
- **Send all shortcuts there.** While on, Alt+Tab, the Windows key and the rest go to the remote PC. Ctrl+Alt+Home always comes back to Wild OS.
- **Keys** to send Ctrl+Alt+Del, the Windows key and Print Screen.
- **Share with the remote PC**, each one a switch per host: clipboard, sound, microphone, printers and a folder. Anything left off, the remote PC cannot reach.
- **Gateway and connection speed** under Advanced, for desktops behind a Remote Desktop gateway or on a slow line.
- **Reconnects** by itself when the network drops, and tells you with a notification if the remote PC disconnects while the window is not in front.
- **Certificates** are checked, and one Remote has not seen before asks first.

## Keychain

<p align="center"><img src="docs/images/keychain.webp" alt="The keychain, showing a key, its public half and the hosts that use it" width="100%"></p>

Keys are ordinary OpenSSH files in `~/.ssh`, so `ssh`, `scp`, `git` and everything else on the PC finds them too. Remote only adds a label.

- Make an ED25519 key on this PC. Keys held on a hardware security key (ED25519-SK), which need a touch to use, and older RSA keys are shown too.
- Import a key, copy its public half, or send it to a server.
- Keys are loaded into the session's ssh-agent. A passphrase is only kept if you ask, in the keyring.

## Security

- **Server identities** are kept in `~/.ssh/known_hosts`, the same file every other SSH program uses. A server never seen before asks first. A server whose identity has changed gets a warning and is never accepted on the way in. ssh itself runs with `StrictHostKeyChecking=yes`.
- **Passwords and passphrases** are only ever stored in the keyring (KWallet), and only when you tick "Save in keyring". Nothing writes a secret to a file.
- **No secrets on a command line.** ssh, ssh-keygen and ssh-add ask Remote for a passphrase through `SSH_ASKPASS` over a socket only your user can reach, so one never appears where another process could read it.
- **The Known hosts page** lists every server identity and lets you remove one, so the next connection asks again.

## Specifications

| | |
| --- | --- |
| Version | 0.1.14 |
| Package | `wildos-remote` |
| App id | `org.wildos.remote` |
| Remote Desktop | FreeRDP 3.32 or newer, through Wild OS's own engine (in `rdp-engine/`) |
| SSH | The system's OpenSSH client |
| File copying | SFTP version 3 over `ssh -s sftp`, sharing the terminal's connection |
| Terminal | QTermWidget, the emulator Wild OS Terminal is built on |
| Keyring | KWallet, through QtKeychain |
| Display | Wayland. "Send all shortcuts there" uses the keyboard shortcuts inhibit protocol, which KWin offers |
| Languages | English and 43 translations |
| Toolkit | Qt 6.8 and QML, KDE Frameworks 6 |
| Licence | GPL-3.0-or-later |

Where Remote keeps things, all of it on this PC:

| What | Where |
| --- | --- |
| Hosts and settings | `~/.config/wildos-remote/` (`hosts.json` never holds a password) |
| Snippets and command history | `~/.local/share/wildos-remote/` |
| SSH keys and known hosts | `~/.ssh/` |
| Passwords and passphrases | The keyring |
| Last screen of each desktop, for its card | The cache folder |

## Install

Remote comes with Wild OS. If you have removed it, open the Store and install **Remote** from the Wild OS section.

It is built for Wild OS and leans on one of its packages, `wildos-ui`, which lives in the [Wild OS repository](https://github.com/wildorigins/wildos/tree/main/packages). It is not packaged for other distributions.

## Build from source

You need Qt 6.8 or newer (Base with its private headers, Declarative, Tools), KDE Frameworks 6 (Config, WindowSystem), QtKeychain, QTermWidget, FreeRDP and WinPR 3.32 or newer, libwayland and wayland-protocols, CMake 3.25 and pkgconf, plus `wildos-ui` from the Wild OS repository. At run time it needs `openssh-client`.

```sh
cmake -S . -B build
cmake --build build
```

The Debian packaging is in `debian/`, so `dpkg-buildpackage -us -uc -b` builds the `.deb` that Wild OS ships.

## Layout

| Folder | What is in it |
| --- | --- |
| `src/` | The C++ behind the window: hosts, host keys, keychain, secrets, SFTP, snippets, terminal and remote desktop |
| `qml/` | The pages and dialogs |
| `rdp-engine/` | The Remote Desktop engine shared with Windows mode: the FreeRDP connection, graphics, clipboard, sound, drives, reconnecting, keyboard and input |
| `i18n/` | Translations |
| `data/` | Icon, desktop entry and terminal colour scheme |
| `debian/` | Packaging |

## Problems

Report problems on the [Wild OS issue list](https://github.com/wildorigins/wildos/issues).
