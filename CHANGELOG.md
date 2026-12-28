# Changelog

## [1.0.0] - 2026-12-28

### Added
- Verified UE 5.8.4 build with `8/8` passing headless automation tests (`0` warnings, `0` errors) across `CommonFrontendUI` and `CommonFrontendUI_LoadingScreen`.
- Measured performance benchmark: `3.37 ms` (10,000 lambda helper round-trips) and `14.72 ms` (1,000 × 20 hybrid tab scan + commit).
- Optional `AssociatedTag` parameter on `UCommonFrontendUI_Subsystem::PushChoiceScreenToModalStackAsync`.
- Pure black-and-white vector icon (`Resources/Icon128.png`) and `1280×640` vector `social-preview.png`.
- `RELEASE_NOTES.md`, clean pre-compiled Win64 binaries (zero `.pdb`), and `.github/workflows/release.yml`.

### Fixed
- Fixed resolution borderless dependency rule in `CommonFrontendSettingsRegistry.cpp`.
- Fixed scratch property buffer init/destroy lifecycle and getter/setter signature checks in `OptionsDataInteractionHelper.cpp`.
- Removed unsafe `ConditionalBeginDestroy()` on `CurrentLayOutWidget` in `CommonFrontendUI_Subsystem.cpp`.
- Replaced raw `this` / `WorldContextObject` / `World` async lambda captures with `TWeakObjectPtr`.
- Guarded `GetGameViewportClient()` for null at the top of `TryDisplayLoadingScreenIfNone()` and reset `InitialShaderCount = -1`.
- Null-guarded `UCommonFrontendLibrary::GetCommonFrontendGameUserSettings()` before calling `ApplySettings(true)` in `ListDataObjectBase.cpp`.
