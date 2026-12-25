# Sonic Workspace Addons Release Notes

Extra desktop widgets, wallpaper plugins and helpers that add more ways to personalise your SonicDE workspace.

## Unreleased

- New Terminal widget: Sonic Terminal with its tabs, split views and find, in a popup from a panel button. Resize the popup and it keeps its size. Opening a terminal anywhere opens the popup with a new tab, and your color scheme's transparency and blur apply behind the terminal text.
- Typing `exit` in the last tab of Terminal Panel now closes the panel, with a new terminal ready for next time; the Terminal widget's popup closes the same way.
- Terminal Panel is now only offered under Add Panel and holds only the terminal. You can have one terminal there or in the Terminal widget, not several: once one is added, neither is offered again until it's removed.
- The keyboard light helpers now keep their messages in SonicDE's usual log files, each under its own name, and the widgets' messages go to the desktop's own log.
- Behind the scenes: the Color Picker and Comic Strip widgets build without warnings, and all of the add-ons' messages go through SonicDE's own logging.

## 6.8.2 (2026-11-10)

- New Terminal Panel widget and panel: Sonic Terminal with its tabs, split views and find, in a panel. "Terminal Panel" under Add Panel creates a top panel that hides itself and comes down when you need it, and opening a terminal anywhere brings it down with a new tab. Your color scheme's transparency and blur apply behind the terminal text, while the tabs and toolbar keep the panel's look.
- Now presents itself with SonicDE names and identity throughout the desktop.
- Fixed the Cover Switch and Flip Switch task switchers not appearing when you press Alt+Tab.
- The Grouping widget can now be made much smaller, instead of taking up about a third of the width and half the height of a 1080p screen at its smallest. It also starts out smaller.
- New Sonic Menu widget, based on kMenu: a compact system menu for your panel with About This Computer, System Settings, System Monitor, System Log, Force Quit, and sleep, restart, shut down, lock and log out. Its power and session entries work with any init system and are hidden when your system can't do them, and you can edit the whole menu, including your own commands and submenus, in its settings.
- Behind the scenes: removed automated tests that need Wayland, and tidied the translations.

## 6.8.0 (2026-10-20)

No SonicDE-specific changes in this release; it brings the package up to date with upstream.

## 6.7.5 (2026-09-12)

- Fewer legacy compatibility packages are needed: the old Plasma and Qt 5 support libraries are no longer required.

## 6.7.4 (2026-07-29)

No SonicDE-specific changes in this release; it brings the package up to date with upstream.

## 6.7.3.1 (2026-08-02)

- The KDE logo has been replaced with the SonicDE logo throughout.
- Behind the scenes: shared code formatting settings.

## 6.7.3 (2026-07-14)

- Behind the scenes: code formatting update.

## 6.7.2.1 (2026-07-10)

- The helper that matches supported keyboards' lighting to your accent colour has been rebuilt to fit in with the rest of SonicDE.
- Behind the scenes: developer tooling support.

## 6.7.2 (2026-06-29)

No SonicDE-specific changes in this release; it brings the package up to date with upstream.

## 6.7.1 (2026-06-23)

No SonicDE-specific changes in this release; it brings the package up to date with upstream.

## 6.7.0 (2026-06-19)

No SonicDE-specific changes in this release; it brings the package up to date with upstream.

## 6.6.5 (2026-05-12)

No SonicDE-specific changes in this release; it brings the package up to date with upstream.

## 6.6.4 (2026-04-07)

- Behind the scenes: code clean-up and a translation sync.
