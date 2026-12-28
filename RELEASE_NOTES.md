# Common Frontend UI `v1.0.0` (Unreal Engine 5.8+)

Production-grade **CommonUI** & **Enhanced Input** frontend framework for **Unreal Engine 5.8+**, featuring activatable widget stacks, a data-driven Settings Registry (`UCommonFrontendSettingsRegistry`), keyboard/gamepad key remapping, modal choice dialogues, and a dedicated Slate loading screen module (`CommonFrontendUI_LoadingScreen`).

## Verified Bugs Fixed (UE 5.8.4)
- **Resolution Dependency Rule (`CommonFrontendSettingsRegistry.cpp`):** Fixed borderless-window resolution gating by setting `SourceSettingName = "GetFullscreenMode"` and disallowing value `"1"` (Borderless).
- **Reflection Property Lifecycle (`OptionsDataInteractionHelper.cpp`):** Switched scratch property buffers to `InitializeValue_InContainer` / `DestroyValue_InContainer` and tightened getter (`NumParms == 1`) / setter (`NonReturnParms >= 1`) signature checks.
- **Unsafe Destroy Removed (`CommonFrontendUI_Subsystem.cpp`):** Removed manual `ConditionalBeginDestroy()` call on `CurrentLayOutWidget`.
- **Weak Lambda Captures (`CommonFrontendUI_Subsystem.cpp`, `AsyncAction_PushFrontendWidget.cpp`, `AsyncAction_PushChoiceScreen.cpp`, `CommonFrontendUI_LoadingScreenSubsystem.cpp`):** Converted raw `this` / `WorldContextObject` / `World` captures in async delegates to `TWeakObjectPtr`.
- **Loading Screen Null Safety (`CommonFrontendUI_LoadingScreenSubsystem.cpp`):** Guarded `GetGameViewportClient()` at the top of `TryDisplayLoadingScreenIfNone()` (before widget class checks) and reset `InitialShaderCount = -1`.
- **Custom Modal Tag Overload (`CommonFrontendUI_Subsystem.h/.cpp`):** Added optional `const FGameplayTag& AssociatedTag = FGameplayTag()` parameter to `PushChoiceScreenToModalStackAsync` (defaults to `CFUI_AssociatedTag_ConfirmationDialog`).
- **Auto-Save Null GUS Guard (`ListDataObjectBase.cpp`):** Null-guarded `UCommonFrontendLibrary::GetCommonFrontendGameUserSettings()` before calling `ApplySettings(true)` so auto-save edits do not crash when a project uses the default `UGameUserSettings`.

## Verification & Performance Profile (UE 5.8.4 Headless)
- **Automation Tests:** `8/8` passing (`0` warnings, `0` errors) in `0.136 s`
  - `CommonFrontendUI.Settings.ResolutionDependencyDisablesBorderless`
  - `CommonFrontendUI.OptionsHelper.StringAndTypedLifecycle`
  - `CommonFrontendUI.Subsystem.NullContextSafety`
  - `CommonFrontendUI.SaveModes.AutoSaveAppliesImmediately`
  - `CommonFrontendUI.SaveModes.BufferedNonAutoSaveAndRevert`
  - `CommonFrontendUI.SaveModes.HybridPerTabIsolation`
  - `CommonFrontendUI.Profile.OptionsHelperAndDirtyScan`
  - `CommonFrontendUI.LoadingScreen.NullViewportAndShaderReset`
- **Measured Performance (`OptionsHelperAndDirtyScan`):**
  - Lambda Helper (`10,000` set+get round-trips): **`3.37 ms`**
  - Hybrid Tab Scan+Commit (`1,000` passes × `20` mixed items): **`14.72 ms`** (`10,000` dirty checks matched)

## Installation
1. Download `CommonFrontendUI-UE5.8-v1.0.0.zip` and extract into your project's `Plugins/` folder.
2. Ensure Epic's **CommonUI** and **Enhanced Input** plugins are enabled.
3. Enable **CommonFrontendUI** under **Edit → Plugins** and restart the editor.

## Included
- Clean `Source/` for `CommonFrontendUI` and `CommonFrontendUI_LoadingScreen`
- Pre-compiled Win64 Editor binaries (`Binaries/Win64/*.dll` + `UnrealEditor.modules`, zero `.pdb`)
- Reference `Content/` showcase assets (`L_Demo`, `CFSR_Default_Plugin`, `CFUDC_Default_Plugin`)
- Pure black-and-white vector icon (`Resources/Icon128.png`)

**License:** [MIT](LICENSE) · Part of the [Unreal Essential Suite](https://github.com/1SHAMAY1/Unreal-Essential-Suite)
