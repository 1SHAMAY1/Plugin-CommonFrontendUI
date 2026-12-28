# Common Frontend UI — Architecture

**Target Engine:** Unreal Engine 5.8+  
**Modules:** `CommonFrontendUI` (`Runtime`), `CommonFrontendUI_LoadingScreen` (`Runtime` / Slate)

## Core Components
- **CommonUI Widget Stacks**: Layered activatable widgets driven by GameplayTags (`CFUI.WidgetStack.*` / `CFUI.AssociatedTag.*`).
- **`UCommonFrontendSettingsRegistry`**: Data-driven settings model connecting UI controls to engine settings and Enhanced Input remapping, supporting auto-save, buffered, and hybrid per-tab persistence.
- **`FOptionsDataInteractionHelper`**: Reflection-based getter/setter helper using `InitializeValue_InContainer` / `DestroyValue_InContainer` with strict return/parameter signature validation.
- **Modal Choice Dialogues**: Reusable async confirmation/warning dialogs with an optional `AssociatedTag` override defaulting to `CFUI_AssociatedTag_ConfirmationDialog`.
- **`CommonFrontendUI_LoadingScreen`**: Decoupled Slate loading screen module with null-viewport guards and shader count reset for clean level transitions.

## Automated Verification (UE 5.8.4)
- `Source/CommonFrontendUI/Private/Tests/CommonFrontendUITests.cpp` (7 tests: dependency rule, reflection lifecycle, subsystem null safety, auto-save, buffered revert, hybrid per-tab isolation, perf benchmark).
- `Source/CommonFrontendUI_LoadingScreen/Private/Tests/CommonFrontendUILoadingScreenTests.cpp` (1 test: null viewport & shader reset).
- Result: **`8/8` passing (`0` warnings, `0` errors)** in `0.136 s`.
