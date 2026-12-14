<div align="center">

[![Build AppImage](https://github.com/dekomote/vermouth/actions/workflows/build-appimage.yml/badge.svg)](https://github.com/dekomote/vermouth/actions/workflows/build-appimage.yml)
[![Build DEB](https://github.com/dekomote/vermouth/actions/workflows/build-deb.yml/badge.svg)](https://github.com/dekomote/vermouth/actions/workflows/build-deb.yml)
[![Build RPM](https://github.com/dekomote/vermouth/actions/workflows/build-rpm.yml/badge.svg)](https://github.com/dekomote/vermouth/actions/workflows/build-rpm.yml)
[![Build Flatpak](https://github.com/dekomote/vermouth/actions/workflows/build-flatpak.yml/badge.svg)](https://github.com/dekomote/vermouth/actions/workflows/build-flatpak.yml)
[![Build Arch Package](https://github.com/dekomote/vermouth/actions/workflows/build-arch.yml/badge.svg)](https://github.com/dekomote/vermouth/actions/workflows/build-arch.yml)

</div>

<p align="center">
  <img src="assets/com.dekomote.vermouth.svg" width="128" height="128" alt="Vermouth logo">
</p>

<h1 align="center">Vermouth</h1>

<p align="center"><strong>Every game you own, in one fast, tiny launcher.</strong><br>
A native C++/Qt Linux launcher. 2.3 MB installed. Zero bloat. KDE-first.</p>


<p align="center">
  <img src="assets/screen1.png?t=1.9" alt="Game library" width="400">
  <img src="assets/screen2.png?t=1.9" alt="Game settings" width="400"><br>
  <img src="assets/screen3.png?t=1.9" alt="Settings dialog showing umu-launcher, Proton, SteamGridDB and RomM configuration" width="400">
  <img src="assets/screen4.png?t=1.9" alt="Right-click context menu with launch and Wine utility options" width="400">
</p>

---

## Table of Contents

- [Table of Contents](#table-of-contents)
- [Why Vermouth](#why-vermouth)
- [What it does](#what-it-does)
- [Requirements](#requirements)
- [Quick start](#quick-start)
- [How to use it](#how-to-use-it)
- [Install a game](#install-a-game)
- [umu-launcher support](#umu-launcher-support)
- [SteamGridDB support](#steamgriddb-support)
- [Steam support](#steam-support)
- [Steam shortcuts](#steam-shortcuts)
- [GOG support](#gog-support)
- [RetroArch support](#retroarch-support)
- [UZDOOM support](#uzdoom-support)
- [RomM support](#romm-support)
- [Themes](#themes)
- [Installing](#installing)
  - [Fedora and Nobara](#fedora-and-nobara)
  - [Bazzite](#bazzite)
  - [OpenSUSE Tumbleweed](#opensuse-tumbleweed)
  - [Ubuntu / Debian](#ubuntu--debian)
  - [Arch Linux / CachyOS](#arch-linux--cachyos)
  - [Nix](#nix)
  - [Flatpak](#flatpak)
  - [AppImage](#appimage)
- [Building from source](#building-from-source)
- [How it works](#how-it-works)
- [Flatpak Notes](#flatpak-notes)
- [Contributing](#contributing)
  - [Code](#code)
  - [Translations](#translations)
  - [AI](#ai)
- [Bug reporting and feature requests](#bug-reporting-and-feature-requests)

---

## Why Vermouth

- **Fast** - a native C++ and Qt 6 app. No Electron, no embedded browser, no bundled Python or Java runtime, so there is nothing between you and your games but the games themselves.
- **Small** - about 2.3 MB installed and a package under 1 MB. One binary, plus icons and translations.
- **Simple** - one window, one grid, and a few settings. Add a game, pick a runtime, press play. Fewer buttons, checks and knobs than the big launchers, just the bare necessities.

---

## What it does

Vermouth is a KDE-first launcher with seven modes:

- **Windows games** - run `.exe` files with Proton or Wine, with umu-launcher support for full Steam Runtime compatibility
- **Native apps** - launch Linux binaries, `.desktop` entries, and AppImages directly
- **Steam games** - import your installed Steam library with one click and launch games directly via Steam
- **GOG games** - log into your GOG account and browse, download, and install your whole library from inside the app, or import games you've already installed from a folder
- **Retro games** - browse and launch your [RomM](https://github.com/rommapp/romm) library via RetroArch, with platform filtering, cover art, and ROM downloads; or add ROM files directly to your library
- **Doom engine games** - launch WAD/PK3 files with [UZDOOM](https://github.com/UZDoom/UZDoom) (beta)
- **DOS games** - launch game folders, programs or `.conf` files with [DOSBox Staging](https://dosbox-staging.github.io/)

It works like Lutris, Heroic, or Bottles, but lighter and KDE-first - less buttons, checks and knobs, just the bare necessities.

**Proton / Wine**
- Searches for Proton versions from your Steam installation automatically, including GE-Proton
- Download the latest GE-Proton with one click if you don't have Steam
- Custom Proton builds go in `~/.local/share/vermouth/protons`
- Wine works too - point it at the binary and set a prefix folder
- Launch options with `%command%` placeholder, same as Steam (e.g. `mangohud %command%`, `GAMEID=12345 %command%`)
- Run a separate `.exe` inside an existing prefix (useful for installers and config tools)
- Run common Wine utilities - winecfg, regedit, winetricks
- Toggle HDR per-session on KDE - sets the required Proton environment variables automatically
- Global launch options per runtime, which each game can override
- GPU selector for systems with more than one GPU - a default in Settings and an override per game

**Library**
- Extracts icons from `.exe` files automatically (requires `icoutils`)
- Create start menu entries and desktop shortcuts that work without opening Vermouth
- Prevent the system from sleeping while a game is running
- SteamGridDB integration for icons, grid art, hero images, and logos

**UI**
- Big screen / Big Picture mode with full gamepad navigation

<p align="center">If you like Vermouth, consider buying me a coffee.</p>

<p align="center" style="text-align:center">
    <a href="https://www.buymeacoffee.com/dekomote" target="_blank"><img src="https://cdn.buymeacoffee.com/buttons/v2/default-violet.png" alt="Buy Me a Coffee" width="217" height="60" style="height: 60px !important;width: 217px !important;" ></a>
</p>

---

## Requirements

- Linux with **KDE Plasma 6** recommended - works on other DEs but without native Plasma styling
- **Qt 6.8+** and **KDE Frameworks 6**
- Proton or Wine for Windows games (GE-Proton can be downloaded from within Vermouth)
- RetroArch with cores installed for retro games
- [UZDOOM](https://github.com/UZDoom/UZDoom) AppImage for Doom engine games (can be downloaded from within Vermouth)
- [DOSBox Staging](https://dosbox-staging.github.io/) for DOS games (can be downloaded from within Vermouth)
- [umu-launcher](https://github.com/Open-Wine-Components/umu-launcher) recommended for best Windows game compatibility (can be downloaded from within Vermouth)
- `icoutils` for automatic icon extraction from `.exe` files

Ubuntu 25.04 / Debian Trixie or newer are required on Debian-based systems due to the Qt 6.8+ dependency.

---

## Quick start

1. [Install Vermouth](#installing) for your distro
2. Click **Add Game** and browse for an `.exe`, binary, ROM, or `.desktop` file
3. Choose a runtime - Proton, Wine, RetroArch, UZDOOM, DOSBox Staging, or native
4. Double-click to launch

For Steam games, use **Menu → Import Steam games** if you don't want to search for game IDs.

---

## How to use it

**Windows / native games:** Click **Add Game**, browse for the `.exe` or binary, choose a runtime (Proton, Wine, or native), and launch from the grid. Optional fields can be omitted - the name and icon are inferred automatically (requires `icoutils` for `.exe` icons), and the prefix is set based on the game name.

The **Launch Options** field wraps the command with tools like `mangohud`, `gamescope`, or `gamemoderun`. Use `%command%` as the placeholder - if omitted, options are prepended automatically. You can also set environment variables here, e.g. `GAMEID=12345 %command%` to pass a Steam App ID to umu-launcher.

**Global launch options:** Open **Settings → Global Launch Options** to set launch options once for every game that uses a runtime. There is one field each for Proton, Wine, Native, UZDOOM, DOSBox Staging, and Steam, for example `gamemoderun %command%`. A game with its own **Launch Options** replaces the global ones for that runtime. When a global option is set, the game editor shows it in the Launch Options field and says whether the game is using it or overriding it. To opt a single game out of the global options, enter `%command%` in its Launch Options field. Installers, `winecfg`, `regedit` and other prefix tools never use the global options. Games added from RomM and RetroArch ROMs don't either.

**Choosing a GPU:** On a system with two or more GPUs, **Settings → Graphics** has a **Default GPU**, and each game's **Advanced Options** has a **GPU** setting that can follow the global one, use the system default, or pick a specific GPU. Vermouth finds your GPUs on its own. The option is hidden when there is only one GPU, and it doesn't apply to Steam and RetroArch games.

**Trainers and other helper programs:** For Proton games run through umu-launcher, the game editor has a **Join running container for this prefix** option (`UMU_CONTAINER_NSENTER`). Turn it on for a trainer, mod manager or similar tool that has to see a game that is already running in the same prefix, so it starts inside the game's container instead of a new one. Leave it off for ordinary games - when no container is running, umu waits several seconds before it gives up and starts a new one, which delays the launch.

**Steam games:** Click **Menu → Import Steam games**. Vermouth scans your Steam library, shows all installed games, and lets you select which ones to import. Art is resolved from your local Steam cache and any gaps are filled from SteamGridDB automatically.

**GOG games:** Open the **GOG Library** tab to log into your GOG account and download, install, and play your games straight from the app. If you'd rather use games you already have on disk, click **Menu → Import GOG games** and point Vermouth at the folder where they live. See [GOG support](#gog-support) for the full rundown.

**RetroArch games:** Click **Add Game**, select **RetroArch** as the runtime, choose the ROM file and platform. Vermouth will pick the right core automatically or prompt you to select one.

**DOS games:** Click **Add Game**, select **DOSBox Staging** as the runtime, and pick a game folder, a DOS program (`.exe`, `.com`, `.bat`), a DOSBox `.conf` file, or a disc image (`.iso`, `.cue` for a CD, `.img`/`.ima` for a floppy). A program has its folder mounted as `C:` by DOSBox; a `.conf` is loaded as is, so its `[autoexec]` section decides what starts. For a folder, Vermouth loads the `dosbox*.conf` file(s) inside it (GOG's `dosbox_<game>.conf` and `_single.conf` pair, or a plain `dosbox.conf`), otherwise runs the only `.bat`/`.exe`/`.com` in it, and only opens a bare DOS prompt when neither is found. Use **Disc images** to mount extra CDs (put on `D:`, several can be swapped in DOSBox) or floppies (`A:`) next to the game, for example the install CD of a game that lives in a folder. A disc image picked as the game itself is mounted as `D:` (CD) or booted (floppy). DOSBox Staging can be downloaded from the runtime picker or picked manually, and each game can override the binary path.

**UZDOOM games:** Click **Add Game**, select **UZDOOM (beta)** as the runtime, pick a base WAD, and optionally add mods (`.wad` or `.pk3`). The UZDOOM AppImage can be downloaded from the runtime picker or picked manually.

**Retro games via RomM:** Configure your RomM server URL and API key in Settings. Switch to the **RomM** tab, and double-click a ROM to download and launch it. Cores can be overridden per game via right-click.

**Big Picture mode:** Click **Big Picture** in the sidebar or press the assigned shortcut to enter full-screen mode. The entire UI is navigable with a gamepad - L1/R1 switch tabs, L2 opens the platform picker in the RomM tab, and face buttons map to the primary actions.

In **Settings** you can:
- Configure [umu-launcher](#umu-launcher-support) for better game compatibility
- Set the default prefix folder and extra Proton scan paths
- Set your RomM server URL, API key, and ROM cache directory
- Configure your SteamGridDB api key etc.

---

## Install a game

**Install a Windows game/launcher from the sidebar.** Click **Menu - Install a Game**, give the game a name, and pick one of the supported launchers - **Amazon Games, Battle.net, EA App, Epic Games Launcher, Rockstar Games, Ubisoft Connect, or Wargaming Game Center**. You can also pick **None - choose an installer exe** to point Vermouth at any installer you already have on disk.

Vermouth then:

1. Downloads the launcher's installer
2. Runs it inside a new prefix generated from the game name (under your default prefix folder)
3. Waits for the installer to finish
4. Adds the game to your library with the launcher's executable set.

A default **Proton or Wine runtime** must be configured in **Settings - Default Runtime** - the installers need it to run.

> **Important:** During the launcher setup, keep the **default install paths** chosen by the installer, and **close the launcher when it opens after the installation finishes**. The game is only added once that launcher window is closed - if you don't, the setup will not complete correctly.

---

## umu-launcher support

Vermouth supports [umu-launcher](https://github.com/Open-Wine-Components/umu-launcher), which runs Proton through the full Steam Runtime (pressure-vessel). This significantly improves game compatibility - especially for games with video cutscenes, media codecs, or anti-cheat. It is strongly recommended.

If `umu-run` is found in your `PATH` or configured in Settings, Vermouth will use it automatically for all Proton launches. You can also download it directly from Settings → umu-launcher.

---

## SteamGridDB support

Vermouth supports [SteamGridDB](https://www.steamgriddb.com) for fetching icons, grid and hero images and logos. You need an API key which you can get by registering an account with them and getting your API key [here](https://www.steamgriddb.com/profile/preferences/api).

---

## Steam support

Vermouth can import your installed Steam library in one click. Go to **Menu → Import Steam games**, select the games you want, and they will appear in your library. Launching them opens Steam directly to that game. Art is fetched from your local Steam cache automatically; any missing artwork is downloaded from SteamGridDB if you have an API key configured.

Steam is detected from all standard install locations, including native and Flatpak installs.

## Steam shortcuts

You can add your games to the **Steam library as non-Steam shortcuts**, so they launch straight from Steam (via Vermouth) instead of needing Vermouth open. This is an **experimental, opt-in** feature.

To enable it, open **Settings → Steam Shortcuts** and turn on **Add to Steam**. Then right-click a game and pick **Create shortcut → Create Steam shortcut**. A small wrapper script is created per game that tells Vermouth to launch it.

> **⚠ Warning — experimental.** This feature works by **rewriting Steam's `shortcuts.vdf`** file directly. It can mess up your existing Steam shortcuts if something goes wrong. Before using it:
> - **Close Steam** completely - writing while Steam is running can be overwritten or corrupted.
> - **Back up `shortcuts.vdf`** first (it lives in `~/.local/share/Steam/userdata/<user-id>/config/shortcuts.vdf`).
> - **Restart Steam** after creating shortcuts so it picks them up.
>
> Games imported from Steam itself are excluded (they're already in your library).

---

## GOG support

There are two ways to get your GOG games into Vermouth.

**GOG Library:** The **GOG Library** tab connects to your GOG account and lists everything you own. Log in once from the tab, then double-click a game to download and install it. Windows games run with your default runtime (Proton or Wine), native Linux games are installed directly.

**Importing an existing installation:** Already have GOG games on disk? Use **Menu → Import GOG games**, point it at the folder they live in, and pick what you want. Windows games run through Proton with a dedicated prefix, native Linux games launch from their `start.sh`.

---

## RetroArch support

ROMs can be added to your library directly - no RomM required. Click **Add Game**, select **RetroArch** as the runtime, pick the ROM file and platform, and it will appear in your library alongside your other games.

Vermouth auto-detects RetroArch cores for each platform. You can override the core per entry from the right-click menu → **Change Core**.

---

## UZDOOM support

Vermouth supports [UZDOOM](https://github.com/UZDoom/UZDoom) (beta) for launching Doom engine games from `.wad` and `.pk3` files. UZDOOM is a fork of GZDoom that runs the classic Doom engine games as well as UEngine titles.

Click **Add Game**, select **UZDOOM (beta)** as the runtime, then:

- Pick the **base WAD** (e.g. `doom2.wad`) as the game file
- Optionally add **mods** - `.wad` or `.pk3` files are supported, loaded in order via `-file`
- The **UZDOOM AppImage** can be downloaded from the runtime picker with one click, or picked from disk; each game can also override the AppImage path

Launch options (e.g. `+map MAP01`) still work through the **Launch Options** field.

---

## RomM support

Vermouth integrates with [RomM](https://github.com/rommapp/romm), a self-hosted retro game library manager. Point Vermouth at your RomM server URL and API key in Settings, and the RomM tab will let you browse platforms and ROMs, download them locally, and launch them with RetroArch.

ROMs are launched via RetroArch. Vermouth will auto-detect whether RetroArch is installed natively or as a Flatpak. You can assign a RetroArch core per game from the right-click menu. Cores must be installed separately in RetroArch before use.

---

## Themes

Vermouth ships a set of bundled color schemes you can pick from in **Settings → Appearance**:

**System** (the default), **Vermouth Dark**, **Vermouth Deep**, **Vermouth Tokyo Night**, **Vermouth Cobalt**, **Vermouth 2077**, **Vermouth Rose**, **Vermouth Magenta**, **Vermouth Sage**, **Vermouth Schoolboard**, and **Vermouth Neon**.

Two settings control which theme is active:

- **Theme** - used in normal windowed mode
- **Dark Theme** - used instead whenever Lights Out or Big Screen mode is on

**Lights Out** is a sidebar toggle (also in the menu) that switches to the Dark Theme without leaving windowed mode - handy for dim rooms. It's a quick session toggle only and always starts off when Vermouth restarts. **Big Screen** (`F11`, or the sidebar/menu action) switches to fullscreen and applies the Dark Theme automatically for the duration.

---

## Installing

### Fedora and Nobara

Vermouth is available on [COPR](https://copr.fedorainfracloud.org/coprs/dekomote/Vermouth/):

```bash
sudo dnf copr enable dekomote/Vermouth
sudo dnf install vermouth
```

### Bazzite

```bash
sudo dnf5 copr enable dekomote/Vermouth
sudo rpm-ostree -y install vermouth
```

Also, you can download the latest package from the [releases page](https://github.com/dekomote/vermouth/releases/latest).

```bash
sudo dnf install ./vermouth-*.rpm
```

### OpenSUSE Tumbleweed

Install via COPR:

```bash
sudo zypper addrepo https://copr.fedorainfracloud.org/coprs/dekomote/Vermouth/repo/opensuse-tumbleweed/dekomote-Vermouth-opensuse-tumbleweed.repo
sudo zypper install vermouth
```

Or install the RPM from the [releases page](https://github.com/dekomote/vermouth/releases/latest):

```bash
sudo zypper install ./vermouth-opensuse-*.rpm
```

### Ubuntu / Debian

Requires Ubuntu 25.04 / Debian Trixie or newer (Qt 6.8+ and KF6 are required).
Download the latest deb package from the [releases page](https://github.com/dekomote/vermouth/releases/latest).

```bash
sudo apt install ./vermouth-*.deb
```

### Arch Linux / CachyOS

Install from the [AUR](https://aur.archlinux.org/packages/vermouth):

```bash
yay -S vermouth
```

Or install the package from the [releases page](https://github.com/dekomote/vermouth/releases/latest):

```bash
sudo pacman -U vermouth-*-arch.pkg.tar.zst
```

Or build from the included PKGBUILD:

```bash
cd packaging && makepkg -si
```

### Nix

With [flakes](https://nixos.wiki/wiki/flakes) enabled, you can build and run Vermouth directly from this repository:

```bash
nix run github:dekomote/vermouth
```

Or build it and run the resulting binary:

```bash
nix build github:dekomote/vermouth
./result/bin/vermouth
```

To install it permanently into your NixOS configuration, add the flake to your inputs and use the `packages.<system>.default` output:

```nix
{
  inputs.vermouth.url = "github:dekomote/vermouth";
  # Optional: build against your system's Qt instead of the one pinned in the flake
  inputs.vermouth.inputs.nixpkgs.follows = "nixpkgs";

  environment.systemPackages = [
    inputs.vermouth.packages.${pkgs.system}.default
  ];
}
```

For development, enter the flake's dev shell to get all build dependencies (CMake, Qt 6, KF6, `icoutils`):

```bash
nix develop github:dekomote/vermouth
```

Then follow the usual build steps from [Building from source](#building-from-source).

### Flatpak

Install it from [flathub](https://flathub.org/en/apps/com.dekomote.vermouth)

```bash
flatpak install com.dekomote.vermouth
```

or

Download the latest flatpak package from the [releases page](https://github.com/dekomote/vermouth/releases/latest).

```bash
flatpak install ./vermouth-*.flatpak
```

> **Note:** The Flatpak sandbox restricts filesystem access to your home directory. If your games or Steam live elsewhere, you'll need to grant additional permissions. See [Flatpak Notes](#flatpak-notes).

### AppImage

Download `Vermouth-*.AppImage` from the [releases page](https://github.com/dekomote/vermouth/releases/latest), make it executable and run it:

```bash
chmod +x Vermouth-*.AppImage
./Vermouth-*.AppImage
```

The AppImage uses your system's `libxkbcommon` and `libxkbcommon-x11` instead of bundling them. Most desktops already have both. If Vermouth fails to start with `Could not load the Qt platform plugin "xcb"`, install `libxkbcommon-x11-0` (Ubuntu, Debian, openSUSE) or `libxkbcommon-x11` (Fedora, Arch).

---

For icon extraction from `.exe` files, install `icoutils` (provides `wrestool` and `icotool`).

---

## Building from source

You need Qt 6.8+, KDE Frameworks 6, and CMake.

**Fedora:**

```bash
sudo dnf install cmake gcc-c++ extra-cmake-modules qt6-qtbase-devel qt6-qtdeclarative-devel \
  qt6-qtquickcontrols2-devel kf6-kirigami-devel kf6-kcoreaddons-devel kf6-ki18n-devel \
  kf6-qqc2-desktop-style icoutils
```

**Ubuntu / Debian:**

```bash
sudo apt install build-essential cmake extra-cmake-modules qt6-base-dev qt6-declarative-dev \
  qt6-tools-dev-tools libkirigami-dev libkf6coreaddons-dev libkf6i18n-dev \
  libkf6qqc2desktopstyle-dev icoutils
```

**Arch Linux:**

```bash
sudo pacman -S --needed base-devel cmake ninja extra-cmake-modules qt6-base qt6-declarative \
  kirigami ki18n kcoreaddons qqc2-desktop-style icoutils
```

Then inside the root folder of the project:

```bash
cmake -B build
cmake --build build
./build/bin/vermouth
```

---

## How it works

Games are stored in `~/.config/vermouth/apps.json`. When umu-launcher is available, Proton is launched through it with `PROTONPATH` and `STEAM_COMPAT_DATA_PATH` set. Without umu, Vermouth calls the `proton run` script directly, the same way Steam does. Wine games get `WINEPREFIX` set and the binary called directly.

---

## Flatpak Notes

When running Vermouth as a Flatpak, it is sandboxed and only has access to your home directory by default. If your games are stored outside your home folder, grant filesystem access using [Flatseal](https://flathub.org/apps/com.github.tchx84.Flatseal) or your desktop environment's application permissions settings. Add the relevant paths under **Filesystem** permissions.

HDR toggle on KDE requires the `org.freedesktop.Flatpak` talk permission — see [Flatpak RetroArch](#flatpak-retroarch) below for how to grant it.

### Flatpak RetroArch

Vermouth detects and launches RetroArch installed as a Flatpak (`org.libretro.RetroArch`). If Vermouth is also running as a Flatpak, an extra permission is needed to let it talk to the host and launch other Flatpak apps:

```bash
flatpak override --user --talk-name=org.freedesktop.Flatpak com.dekomote.vermouth
```

You can also add it via Flatseal under **Session Bus** → **Talks**.

---

## Contributing

Contributions are welcome. Please open a pull request on [GitHub](https://github.com/dekomote/vermouth).

### Code

Build from source (see [Building from source](#building-from-source)), make your changes, and open a pull request. Keep changes focused - one feature or fix per PR.

### Translations

Vermouth uses the KDE i18n system (gettext `.po` files). To add or update a translation:

1. Create a folder `po/<language_code>/` (e.g. `po/fr/` for French, `po/pt_BR/` for Brazilian Portuguese).
2. Copy `po/vermouth.pot` into it as `vermouth.po` (e.g. `po/fr/vermouth.po`).
3. Fill in the `msgstr` fields with your translations.
4. Open a pull request with your new folder.

To update an existing translation after new strings have been added:

```bash
sh po/update-pot.sh     # regenerate vermouth.pot from source
sh po/update-po.sh      # merge new strings into all .po files
```

Then fill in any new empty `msgstr ""` entries in your `.po` file.

### AI

Contributions made with the help of AI tools are accepted, as long as they are quality code. Please make sure the code is read and tested by you before opening a pull request.

---

## Bug reporting and feature requests

Please use the [issue tracker](https://github.com/dekomote/vermouth/issues) for bug reports and feature requests.
