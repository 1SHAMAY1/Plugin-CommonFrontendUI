# Common Frontend UI — Architecture

**Target Engine:** Unreal Engine 5.8+  
**Modules:** `CommonFrontendUI` (`Runtime`), `CommonFrontendUI_LoadingScreen` (`Runtime` / Slate)

## Core Components
- **CommonUI Widget Stacks**: Layered activatable widgets driven by GameplayTags (`UI.Layer.Menu`, etc.).
- **`UCommonFrontendSettingsRegistry`**: Data-driven settings model connecting UI controls to engine settings and Enhanced Input remapping.
- **Modal Choice Dialogues**: Reusable async confirmation/warning dialogs.
- **`CommonFrontendUI_LoadingScreen`**: Decoupled Slate loading screen module that runs cleanly across level transitions.
