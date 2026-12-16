# Fab listing prep

Drafts for listing this plugin on Fab. Nothing here has been submitted.

## Listing fields

- **Title:** Gamebeast: Analytics, A/B Testing, and Remote Config
- **Product type:** Code plugin (Tools & Plugins)
- **Price:** Free
- **Engine versions:** 5.3 through 5.9 (the changelog for 0.1.1 lists 5.3 to 5.9 as building from this source)
- **Documentation:** https://docs.gamebeast.gg/sdk/unreal
- **Support:** support@gamebeast.gg, https://github.com/GamebeastGG/gamebeast-unreal/issues
- **Publisher website:** https://gamebeast.gg

### Short description

Add analytics, experiments, and remote config to your Unreal Engine game in one step. Send events from C++ or Blueprint, change values from the dashboard, and run A/B tests without shipping a patch.

### Long description

Gamebeast is an analytics and experimentation platform for apps, websites, and games. This plugin is its Unreal Engine SDK, with the same API in C++ and Blueprint.

Paste your SDK key in Project Settings > Plugins > Gamebeast and the SDK starts itself on the first frame of every game instance, including Play In Editor. Or call `SetupWithOptions` from your GameInstance to pass a player id and targeting properties.

- **Analytics markers:** send events with `SendMarker`. Markers are batched, retried with backoff, and saved under `Saved/Gamebeast/` when the game goes to the background or shuts down, so they're sent on the next launch. Vectors are sent in the shape heatmaps read.
- **Remote configurations:** read values from the Gamebeast dashboard by path, get typed values, and react to live changes with `Observe`. Values are cached on the device per build and user.
- **Experiments:** configurations are evaluated per user, so A/B test groups are already applied to the values you read.
- **Cohorts:** the **Is Cohort Member** async node (or `IsMember` in C++) checks whether the local user is in a segment built on the dashboard.
- **Targeting:** the SDK sends platform, device, country, language, game version, and engine version with each evaluation. Add your own properties for anything else.
- **Identity:** an anonymous id is created and saved per device. Call `Identify` after login and `ResetIdentity` after logout.

AI agents can set up the plugin and plan your events through the Gamebeast MCP server: https://docs.gamebeast.gg/docs/mcp

A Gamebeast account is required. Sign up at https://dashboard.gamebeast.gg/.

### Technical details

- Code modules: `Gamebeast` (Runtime).
- Engine module dependencies: Core, CoreUObject, Engine, DeveloperSettings, Json, JsonUtilities, HTTP, and EngineSettings.
- Network replicated: no. The SDK runs per game instance on clients (and optionally on dedicated servers).
- Supported platforms: every platform the engine's HTTP module supports. List only the platforms you have tested in the Fab form.
- Documentation: https://docs.gamebeast.gg/sdk/unreal

### Tags

analytics, product analytics, game analytics, A/B testing, experiments, remote config, live ops, telemetry, Blueprint, MCP

## .uplugin fields Fab reads

| Field | In this repo | Notes |
| --- | --- | --- |
| `FriendlyName`, `Description`, `VersionName`, `CreatedBy`, `CreatedByURL` | Yes | |
| `Category` | Yes (`Analytics`) | |
| `DocsURL` | Yes | https://docs.gamebeast.gg/sdk/unreal |
| `SupportURL` | Yes | GitHub issues |
| `FabURL` | No | Set in the packaged copy once the listing exists: `com.epicgames.launcher://ue/Fab/product/<listing-id>`. `MarketplaceURL` is the older field for the same thing and isn't needed for Fab. |
| `EngineVersion` | No, on purpose | Set per packaged copy (for example `5.3.0`). Leaving it out of the repo keeps the source plugin loading without prompts on every engine version. |
| `SupportedTargetPlatforms` | No, on purpose | Set per packaged copy to the platforms you tested. Setting it in the repo would stop the plugin building for platforms not listed. |
| `IsBetaVersion` | `true` | Decide whether the Fab release should still show as beta. |
| Icon | `Resources/Icon128.png` | |

## Packaging steps

Fab takes one upload per engine version and builds each upload itself, so the zip holds source, not binaries.

1. Stage a clean copy:

   ```bash
   mkdir -p /tmp/fab
   git archive --format=tar --prefix=Gamebeast/ HEAD | tar -x -C /tmp/fab
   rm -rf /tmp/fab/Gamebeast/{STORE_LISTING.md,context7.json,.github,.gitignore}
   mkdir -p /tmp/fab/Gamebeast/Content
   ```

2. Stamp the per-version fields into the staged `Gamebeast.uplugin` (replace the version, platforms, and listing id):

   ```bash
   python3 - <<'PY'
   import json
   p = "/tmp/fab/Gamebeast/Gamebeast.uplugin"
   d = json.load(open(p))
   d["EngineVersion"] = "5.3.0"
   d["SupportedTargetPlatforms"] = ["Win64", "Mac", "Linux"]
   d["FabURL"] = "com.epicgames.launcher://ue/Fab/product/<listing-id>"
   for m in d["Modules"]:
       m["PlatformAllowList"] = d["SupportedTargetPlatforms"]
   json.dump(d, open(p, "w"), indent="\t")
   PY
   ```

3. Build it with that engine version to catch errors before Fab does:

   ```bat
   "C:\Program Files\Epic Games\UE_5.3\Engine\Build\BatchFiles\RunUAT.bat" BuildPlugin ^
     -Plugin="C:\fab\Gamebeast\Gamebeast.uplugin" ^
     -Package="C:\fab\out\Gamebeast_5.3" ^
     -TargetPlatforms=Win64 -StrictIncludes
   ```

   On macOS use `Engine/Build/BatchFiles/RunUAT.sh` and `-TargetPlatforms=Mac`.

4. Zip the staged `Gamebeast/` folder (not the BuildPlugin output, and without `Binaries/` or `Intermediate/`) as `Gamebeast_5.3.zip`.
5. Repeat steps 2 to 4 for each engine version (5.3, 5.4, 5.5, 5.6, 5.7, 5.8, and 5.9), changing `EngineVersion` each time.
6. In Fab, add each zip to the listing under its engine version and submit. If Fab's build fails, the listing goes back to draft with the error log.

## What's still needed

- **Fab publisher account:** an Epic Games account with two-factor authentication, a Fab seller profile, and the publisher agreement accepted.
- **Payment and tax details:** only required for paid listings. A free listing still needs the seller profile.
- **License decision:** Fab distributes products under its own Fab license terms. Confirm that fits alongside the Gamebeast Community License in this repo.
- **Media:** a thumbnail and gallery images (Blueprint nodes, the Project Settings page, and the dashboard showing markers). Check the sizes Fab's listing form asks for.
- **Optional trailer** (YouTube link).
- **Tested platforms** to list in `SupportedTargetPlatforms` and the Fab form.
- **Support email** confirmed for the listing.
