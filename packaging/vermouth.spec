Name:           vermouth
Version:        2.11.0
Release:        1%{?dist}
Summary:        A no-frills Wine/Proton game launcher for KDE
License:        MIT
URL:            https://github.com/dekomote/vermouth
Source0:        %{url}/archive/v%{version}/%{name}-%{version}.tar.gz

BuildRequires:  cmake >= 3.20
BuildRequires:  extra-cmake-modules

%if 0%{?suse_version}
BuildRequires:  gcc-c++
BuildRequires:  qt6-base-devel
BuildRequires:  qt6-declarative-devel
BuildRequires:  kf6-kirigami-devel
BuildRequires:  kf6-kcoreaddons-devel
BuildRequires:  kf6-ki18n-devel
BuildRequires:  kf6-kcolorscheme-devel kf6-kconfig-devel
BuildRequires:  kf6-qqc2-desktop-style-devel
BuildRequires:  icoutils
BuildRequires:  SDL2-devel
%else
BuildRequires:  qt6-qtbase-devel
BuildRequires:  qt6-qtdeclarative-devel
BuildRequires:  qt6-qtquickcontrols2-devel
BuildRequires:  kf6-kirigami-devel
BuildRequires:  kf6-kcoreaddons-devel
BuildRequires:  kf6-ki18n-devel
BuildRequires:  kf6-kcolorscheme-devel kf6-kconfig-devel
BuildRequires:  kf6-qqc2-desktop-style
BuildRequires:  icoutils
BuildRequires:  SDL2-devel
%endif

%if 0%{?suse_version}
Requires:       libQt6Core6
Requires:       libQt6Gui6
Requires:       libQt6Network6
Requires:       libQt6DBus6
Requires:       libQt6Widgets6
Requires:       libQt6Qml6
Requires:       libQt6Quick6
Requires:       libQt6QuickControls2-6
Requires:       kf6-kirigami
%else
Requires:       qt6-qtbase
Requires:       qt6-qtdeclarative
Requires:       qt6-qtquickcontrols2
Requires:       kf6-kirigami
%endif
Recommends:     icoutils
Recommends:     SDL2

%description
Vermouth is a KDE-first game and application launcher. Run native Linux apps
and games, Windows titles through Proton or Wine, and retro games via your
RomM library with RetroArch - all from one place.

%prep
%autosetup

%build
%cmake
%cmake_build

%install
%cmake_install

%files
%license LICENSE
%{_bindir}/vermouth
%{_datadir}/applications/com.dekomote.vermouth.desktop
%{_datadir}/icons/hicolor/scalable/apps/com.dekomote.vermouth.svg
%{_datadir}/metainfo/com.dekomote.vermouth.metainfo.xml
%{_datadir}/locale/*/LC_MESSAGES/vermouth.mo

%changelog
* Tue Dec 15 2026 Dejan Noveski <deko@duck.com> - 2.11.0-1
- Relative last played time in the game grid, new logo, AppImage works on distros with SDL3, artwork refreshed in the edit dialog is saved when the dialog is closed, Russian and Chinese translations
* Mon Dec 07 2026 Dejan Noveski <deko@duck.com> - 2.10.0-1
- Install option for opened exe and msi files, Duplicate in the game menu, working directory option for Wine and Proton games, wheel scrolling follows the system setting
* Wed Nov 25 2026 Dejan Noveski <deko@duck.com> - 2.9.0-1
- Settings and game list backup and restore, Proton-Wineland downloads, running games tracked per entry, Nix flake wraps Qt
* Tue Nov 17 2026 Dejan Noveski <deko@duck.com> - 2.8.0-1
- Startup check for umu-launcher and default Proton updates, "Latest" Proton builds that update in place, configurable assets, Proton, Wine and prefix folders with move and game update, GOG library switch (off by default), LSFG support removed
* Tue Oct 27 2026 Dejan Noveski <deko@duck.com> - 2.7.0-1
- Environment variable presets with a preset editor, runtime filter shows only runtimes that have games with their counts
* Wed Oct 14 2026 Dejan Noveski <deko@duck.com> - 2.6.1-1
- Fix the GPU selector failing to load in the AppImage
* Tue Oct 13 2026 Dejan Noveski <deko@duck.com> - 2.6.0-1
- DOSBox Staging runtime for DOS games (folders, programs, .conf files and ISO/CUE/IMG disc images, with a one-click download), GPU selection in Settings and per game, runtime filter in the game grid
* Wed Oct 07 2026 Dejan Noveski <deko@duck.com> - 2.5.0-1
- Global launch options per runtime (Proton, Wine, native, UZDOOM, Steam) that each game can override, per-game option to join a running umu container, faster Proton launches, refreshed GOG icon and menu labels
* Sun Oct 04 2026 Dejan Noveski <deko@duck.com> - 2.4.0-1
- Stop button on running game cards, launch options and env vars for Steam games, Steam games tracked until they exit, Flatpak-aware Steam warnings, icoutils for Flatpak icon extraction
* Tue Sep 29 2026 Dejan Noveski <deko@duck.com> - 2.3.1-1
- Automatic runtime setup and install-a-game button on the welcome screen, unified view mode button, apps.json power-loss data-loss fix, RomM ROM file fix
* Sat Sep 19 2026 Dejan Noveski <deko@duck.com> - 2.3.0-1
- Live game log window, optional grid scroll bar, hiding a game keeps the scroll position, default Proton follows settings
* Tue Sep 15 2026 Dejan Noveski <deko@duck.com> - 2.2.2-1
- Last played date stamp and sort, Auto HDR, hidden app edit fix, RomM platform filter overlay fix, GOG cache reorganized
* Fri Sep 11 2026 Dejan Noveski <deko@duck.com> - 2.2.1-1
- Fix Battle.net and other installed launchers in flatpak, KDE status bar permission
* Thu Sep 10 2026 Dejan Noveski <deko@duck.com> - 2.2.0-1
- Theme switcher, dark theme for Lights Out and Big Screen, cross-platform theming fixes
* Tue Sep 8 2026 Dejan Noveski <deko@duck.com> - 2.1.0-1
- Game installers, steam shortcuts
* Mon Aug 31 2026 Dejan Noveski <deko@duck.com> - 2.0.3-1
- Advanced options, env vars, protons
* Tue Aug 11 2026 Dejan Noveski <deko@duck.com> - 2.0.2-1
- Play time support, runtime fixes
* Wed Aug 5 2026 Dejan Noveski <deko@duck.com> - 2.0.1-1
- UZDOOM runtime, Default runtime, Sort
* Wed Jul 15 2026 Dejan Noveski <deko@duck.com> - 1.9.7-1
- Hide/Visibility UI, Deletion workflow changes
* Wed Jul 8 2026 Dejan Noveski <deko@duck.com> - 1.9.6-1
- UI fixes
* Mon Jun 29 2026 Dejan Noveski <deko@duck.com> - 1.9.5-1
- Lazy cover-cache dirs, translation stubs
* Fri Jun 26 2026 Dejan Noveski <deko@duck.com> - 1.9.4-1
- Hero art view improvements
* Tue Jun 23 2026 Dejan Noveski <deko@duck.com> - 1.9.3-1
- Winetricks fix
* Sat Jun 13 2026 Dejan Noveski <deko@duck.com> - 1.9.2-1
- Gog store implementation
* Sun Jun 6 2026 Dejan Noveski <deko@duck.com> - 1.9.1-1
- UI/UX Improvements, code cleanup
* Thu Jun 4 2026 Dejan Noveski <deko@duck.com> - 1.8.5-1
- Gog games import
* Sun May 31 2026 Dejan Noveski <deko@duck.com> - 1.8.4-1
- Flapak and shortcut fixes
* Wed May 27 2026 Dejan Noveski <deko@duck.com> - 1.8.3-1
- Default grid, welcome screen, fallback covers
* Fri May 15 2026 Dejan Noveski <deko@duck.com> - 1.8.2-1
- Welcome screen
* Fri May 15 2026 Dejan Noveski <deko@duck.com> - 1.8.1-1
- Wine works like proton now.
* Sat May 9 2026 Dejan Noveski <deko@duck.com> - 1.7.5-1
- Bugfixes
* Thu May 7 2026 Dejan Noveski <deko@duck.com> - 1.7.4-1
- Glow up
* Wed May 6 2026 Dejan Noveski <deko@duck.com> - 1.7.2-1
- Fixes for Umu, dark mode and icons
* Mon May 4 2026 Dejan Noveski <deko@duck.com> - 1.7.1-1
- Steam runner, refactors
* Mon May 4 2026 Dejan Noveski <deko@duck.com> - 1.6.3-1
- Fix for winetricks
* Mon May 4 2026 Dejan Noveski <deko@duck.com> - 1.6.2-1
- Background regression fix
* Sun May 3 2026 Dejan Noveski <deko@duck.com> - 1.6.1-1
- RomM integration, dark mode fixes
* Thu Apr 30 2026 Dejan Noveski <deko@duck.com> - 1.5.1-1
- SteamGridDB integration, fixes
* Mon Apr 27 2026 Dejan Noveski <deko@duck.com> - 1.4.1-1
- Launch native apps
* Sat Apr 25 2026 Dejan Noveski <deko@duck.com> - 1.3.5-1
- Lights off mode, Big Picture mode
* Tue Apr 21 2026 Dejan Noveski <deko@duck.com> - 1.3.4-1
- Single prefix fix, HDR Enable fix for full gamut monitors
* Mon Apr 20 2026 Dejan Noveski <deko@duck.com> - 1.3.3-1
- Single prefix support, known exe launch, Stop button, HDR disable, translations
* Fri Apr 17 2026 Dejan Noveski <deko@duck.com> - 1.3.2-1
- UMU prefix fixed, added single instance support
* Fri Apr 17 2026 Dejan Noveski <deko@duck.com> - 1.3.1-1
- Update to 1.3.1 - HDR and UMU
* Tue Apr 14 2026 Dejan Noveski <deko@duck.com> - 1.2.1-1
- Initial COPR package
