# CommonFrontendUI — C++ & Blueprint API Reference

> Part of the nested documentation for **CommonFrontendUI**: [README](../README.md) · [User Guide](USER_GUIDE.md) · [Architecture](ARCHITECTURE.md)

## Complete C++ & Blueprint API Reference

> Verified directly from `Source/**/Public/*.h`. Every signature, access flag, and description below matches the actual header declarations.

### `UFrontendSettingEditCondition` (`Source/CommonFrontendUI/Public/Data/CommonFrontendSettingsRegistry.h`)

| Function Signature | Access | Purpose |
| :--- | :---: | :--- |
| `bool CanEdit(UGameUserSettings* Settings) const` | BP Native Event | Returns true if the setting should be editable. |

### `UCommonFrontendUI_Subsystem` (`Source/CommonFrontendUI/Public/Subsystems/CommonFrontendUI_Subsystem.h`)

| Function Signature | Access | Purpose |
| :--- | :---: | :--- |
| `UCommonPrimaryLayoutWidget* GetCurrentLayoutWidget() const` | BP Pure | Returns the current primary layout widget being displayed (can be null) |
| `UCommonFrontendUI_DataConfig* GetWidgetDataConfig() const` | BP Pure | Returns the current UI data config asset (can be null if not loaded) |
| `FWidgetStackData GetWidgetStackDataForWidget(TSubclassOf<UCommonFrontendActivatableWidget> WidgetToCheck) const` | BP Pure | Gets the widget stack data associated with a specific widget class. @param WidgetToCheck - Widget class to lookup @return Stack data for that widget |
| `FUIInputConfig GetInputConfigForWidget(TSubclassOf<UCommonFrontendActivatableWidget> WidgetToCheck) const` | BP Pure | Gets the input config associated with a specific widget class. @param WidgetToCheck - Widget class to check @return Input configuration info |

### `UAsyncAction_PushChoiceScreen` (`Source/CommonFrontendUI/Public/Utility/Async/AsyncAction_PushChoiceScreen.h`)

| Function Signature | Access | Purpose |
| :--- | :---: | :--- |
| `static UAsyncAction_PushChoiceScreen* PushChoiceScreen(const UObject* WorldContextObject, FText ScreenTitle, FText ScreenMessage, const TArray<FString>& ButtonLabels)` | BP Callable | — |

### `UAsyncAction_PushFrontendWidget` (`Source/CommonFrontendUI/Public/Utility/Async/AsyncAction_PushFrontendWidget.h`)

| Function Signature | Access | Purpose |
| :--- | :---: | :--- |
| `static UAsyncAction_PushFrontendWidget* PushWidget(UObject* WorldContextObject, UPARAM(meta = (Categories = "CFUI.AssociatedTag")) FGameplayTag AssociatedTag, bool bAutoFocus = false)` | BP Callable | Pushes a frontend widget to the active screen stack based on the given associated tag. @param WorldContextObject Context object (usually player controller or world). @param AssociatedTag The gameplay tag used to identify the widget entry. @param bAutoFocus Whether to auto-focus the widget after push. |

### `UAsyncAction_PushFrontendWidgetToStack` (`Source/CommonFrontendUI/Public/Utility/Async/AsyncAction_PushFrontendWidgetToStack.h`)

| Function Signature | Access | Purpose |
| :--- | :---: | :--- |
| `static UAsyncAction_PushFrontendWidgetToStack* PushWidgetToStack(UObject* WorldContextObject, UPARAM(meta = (Categories = "CFUI.WidgetStack")) FGameplayTag StackTag, TSoftClassPtr<UCommonFrontendActivatableWidget> WidgetClass, bool bAutoFocus = false)` | BP Callable | Pushes the specified widget class to a UI stack defined by a gameplay tag. @param WorldContextObject Context object (usually player controller or world). @param StackTag The gameplay tag representing the UI stack to push to. @param WidgetClass The soft class of the widget to create and push. @param bAutoFocus Should the widget be focused automatically. |

### `UAsyncAction_RegisterFrontendUI_Config` (`Source/CommonFrontendUI/Public/Utility/Async/AsyncAction_RegisterFrontendUI_Config.h`)

| Function Signature | Access | Purpose |
| :--- | :---: | :--- |
| `static UAsyncAction_RegisterFrontendUI_Config* RegisterFrontendUI_Config(UObject* WorldContextObject, UCommonFrontendUI_DataConfig* Config)` | BP Callable | Registers and loads a frontend UI using the specified config asset. @param WorldContextObject Required context object (typically the GameInstance or World). @param Config The frontend UI data config asset to load and register. @return An instance of this async node to bind result delegates to. |

### `UCommonFrontendGameUserSettings` (`Source/CommonFrontendUI/Public/Utility/CommonFrontendGameUserSettings.h`)

| Function Signature | Access | Purpose |
| :--- | :---: | :--- |
| `float GetCurrentDisplayGamma() const` | BP Callable | Gets the current display gamma setting. |
| `void SetCurrentDisplayGamma(float InNewGamma)` | BP Callable | Sets the display gamma level. |
| `float GetMasterVolume() const` | BP Callable | — |
| `void SetMasterVolume(float NewValue)` | BP Callable | — |
| `float GetMusicVolume() const` | BP Callable | — |
| `void SetMusicVolume(float NewValue)` | BP Callable | — |
| `float GetSFXVolume() const` | BP Callable | — |
| `void SetSFXVolume(float NewValue)` | BP Callable | — |
| `float GetUIVolume() const` | BP Callable | — |
| `void SetUIVolume(float NewValue)` | BP Callable | — |
| `float GetVoiceChatVolume() const` | BP Callable | — |
| `void SetVoiceChatVolume(float NewValue)` | BP Callable | — |
| `bool GetVoiceChatEnabled() const` | BP Callable | — |
| `void SetVoiceChatEnabled(bool bEnable)` | BP Callable | — |
| `bool GetPushToTalkEnabled() const` | BP Callable | — |
| `void SetPushToTalkEnabled(bool bEnable)` | BP Callable | — |
| `void PreloadAudioAssets()` | BP Callable | Preloads all audio assets defined in DeveloperSettings to avoid hitches during runtime. |
| `void ApplyAudioSettings()` | BP Callable | Applies audio settings based on the bindings defined in CommonFrontendDeveloperSettings. |
| `void ApplySettingsExt()` | BP Native Event | Called after ApplySettings and before RequestUIUpdate and SaveSettings to allow Blueprint extensions. Override this in BP to add custom logic when settings are applied. |

### `UCommonFrontendLibrary` (`Source/CommonFrontendUI/Public/Utility/CommonFrontendLibrary.h`)

| Function Signature | Access | Purpose |
| :--- | :---: | :--- |
| `static UCommonFrontendGameUserSettings* GetCommonFrontendGameUserSettings()` | BP Pure | Retrieves the Common Frontend Game User Settings. Returns nullptr if the engine or game user settings are unavailable. |
| `static bool HasValidBenchmarkSettings()` | BP Pure | Checks if valid hardware benchmark results exist (CPU & GPU > 0). |

### `UCommonFrontendOptionsWidget` (`Source/CommonFrontendUI/Public/Widgets/CommonFrontendOptionsWidget.h`)

| Function Signature | Access | Purpose |
| :--- | :---: | :--- |
| `void OnOptionsTabSelected(FName TabId)` | C++ / UObject | Callback when a new tab is selected in the tab list widget. |

### `UCommonPrimaryLayoutWidget` (`Source/CommonFrontendUI/Public/Widgets/CommonPrimaryLayoutWidget.h`)

| Function Signature | Access | Purpose |
| :--- | :---: | :--- |
| `void RegisterWidgetStack(UPARAM(meta = (Categories = "CFUI.WidgetStack")) FGameplayTag InStackTag, UCommonActivatableWidgetContainerBase* InStack)` | BP Callable | Registers a widget stack that can be referenced later by a gameplay tag. Should be called during initialization or construction. @param InStackTag A gameplay tag identifying the stack (e.g., CFUI.WidgetStack.HUD). @param InStack The widget stack container to register. |

### `UCommonFrontendButtonBase` (`Source/CommonFrontendUI/Public/Widgets/Components/CommonFrontendButtonBase.h`)

| Function Signature | Access | Purpose |
| :--- | :---: | :--- |
| `void SetButtonText(FText InText)` | BP Callable | Sets the main display text shown on the button. @param InText The new text to display. |
| `FText GetButtonDisplayText() const` | BP Callable | Gets the current display text of the button. @return The current button text. |
| `void SetButtionDisplayImage(const FSlateBrush& InBrush)` | BP Callable | Sets the display image on the button via a Slate brush. @param InBrush The brush to use for the button image. |

### `UCommonFrontendRotator` (`Source/CommonFrontendUI/Public/Widgets/Components/CommonFrontendRotator.h`)

| Function Signature | Access | Purpose |
| :--- | :---: | :--- |
| `void SetSelectedOptionByText(const FText& InTextOption)` | BP Callable | Sets the currently selected option by matching display text. @param InTextOption The display text of the option to select. |

### `UCommonFrontendTabListWidgetBase` (`Source/CommonFrontendUI/Public/Widgets/Components/CommonFrontendTabListWidgetBase.h`)

| Function Signature | Access | Purpose |
| :--- | :---: | :--- |
| `void RequestRegisterTab(const FName& InTabID, const FText& InTabDisplayName)` | BP Callable | Registers a tab at runtime with the specified tab ID and display name. @param InTabID Unique name identifier for the tab. @param InTabDisplayName Text to be displayed on the tab button. |
| `void SelectNextTab()` | BP Callable | — |
| `void SelectPreviousTab()` | BP Callable | — |

### `UListEntryWidgetBase` (`Source/CommonFrontendUI/Public/Widgets/ListEntries/ListEntryWidgetBase.h`)

| Function Signature | Access | Purpose |
| :--- | :---: | :--- |
| `void BP_OnListEntryWidgetHovered(bool bWasHovered, bool bIsEntryWidgetStillSelected)` | BP Implementable | Called from Blueprint to respond to entry hover changes. |
| `UWidget* BP_GetWidgetToFocusForGamepad() const` | BP Implementable | Blueprint hook to determine which widget inside this entry should receive focus for gamepad navigation. |
| `void BP_OnToggleEntryWidgetHighlightState(bool bShouldHighlight)` | BP Implementable | Blueprint hook for toggling visual highlight (e.g., when selected or hovered). |

### `UListEntryWidgetNestedTab` (`Source/CommonFrontendUI/Public/Widgets/ListEntries/ListEntryWidgetNestedTab.h`)

| Function Signature | Access | Purpose |
| :--- | :---: | :--- |
| `void OnTabSelected(FName TabID)` | C++ / UObject | — |

### `UListEntryWidgetScalar` (`Source/CommonFrontendUI/Public/Widgets/ListEntries/ListEntryWidgetScalar.h`)

| Function Signature | Access | Purpose |
| :--- | :---: | :--- |
| `void OnSliderValueChanged(float Value)` | C++ / UObject | Callback when the slider value is changed by user interaction |
| `void OnSliderMouseCaptureBegin()` | C++ / UObject | Callback when the user begins dragging the slider |

### `ICommonFrontendLoadingScreenInterface` (`Source/CommonFrontendUI_LoadingScreen/Public/CommonFrontendLoadingScreenInterface.h`)

| Function Signature | Access | Purpose |
| :--- | :---: | :--- |
| `void OnLoadingScreenStarted()` | BP Native Event | Called when the loading screen becomes visible. Use this to: - Pause gameplay logic - Disable input - Show additional UI elements |
| `void OnLoadingScreenEnded()` | BP Native Event | Called when the loading screen is removed from view. Use this to: - Resume gameplay logic - Re-enable input - Hide or transition out related UI |

### `UCommonFrontendUI_LoadingScreenSubsystem` (`Source/CommonFrontendUI_LoadingScreen/Public/CommonFrontendUI_LoadingScreenSubsystem.h`)

| Function Signature | Access | Purpose |
| :--- | :---: | :--- |
| `FString GetCurrentLoadingReason() const` | BP Pure | @brief Returns the current loading reason message. @return FString The current loading reason. |
| `float GetCurrentProgress() const` | BP Pure | @brief Returns the current loading progress. @return float The current loading progress, ranging from 0.0 to 1.0. |
| `void OpenLevelWithLoadingScreen(UObject* WorldContextObject, TSoftObjectPtr<UWorld> Level, bool bAbsolute, FString Options, float Delay = 0.2f)` | BP Callable | @brief Opens a new level after displaying a loading screen, with an optional delay. This function first activates the loading screen, waits for the specified delay, and then initiates level travel. It's a high-level wrapper around OpenLevel for seamless transitions. @param Level The soft object pointer to the level to open. @param bAbsolute If true, the travel is absolute. @param Options Additional options for level travel. @param Delay The delay in seconds before the level transition begins. A short delay allows the loading screen to render before the game thread is blocked by loading. |
| `void ServerTravelWithLoadingScreen(const FString& MapName, bool bAbsolute, FString Options, float Delay = 0.2f)` | BP Callable | @brief Initiates server travel to a new map, taking all connected clients along. This function is for server-side execution. It shows the loading screen for the local player on the server (if any) and then initiates the server travel. @param MapName The name of the map to travel to. Can be an absolute path or a short name. @param bAbsolute If true, the travel is absolute. @param Options Additional options to append to the URL. @param Delay The delay in seconds before the travel begins. A short delay allows the loading screen to render. |
