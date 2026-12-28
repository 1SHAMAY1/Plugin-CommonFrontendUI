#include "Misc/AutomationTest.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "Data/CommonFrontendSettingsRegistry.h"
#include "Engine/GameInstance.h"
#include "Data/OptionsDataInteractionHelper.h"
#include "HAL/PlatformTime.h"
#include "Subsystems/CommonFrontendUI_Subsystem.h"
#include "Widgets/DataObject/ListDataObjectScalar.h"
#include "Widgets/DataObject/ListDataObjectString.h"

namespace
{
	bool IsSettingDirty(const UListDataObjectValue* Obj)
	{
		return Obj && Obj->IsDirty();
	}

	UListDataObjectScalar* MakeScalarSetting(
		bool bAutoSave,
		float& BackingValue,
		float DefaultValue,
		const FName& DataID)
	{
		UListDataObjectScalar* Obj = NewObject<UListDataObjectScalar>();
		Obj->SetDataID(DataID);
		Obj->SetDisplayValueRange(TRange<float>(0.0f, 1.0f));
		Obj->SetOutputValueRange(TRange<float>(0.0f, 1.0f));
		Obj->SetDefaultValueFromString(FString::SanitizeFloat(DefaultValue));
		Obj->SetShouldApplySettingsImmediately(bAutoSave);
		Obj->SetBufferChanges(!bAutoSave);
		Obj->SetDataDynamicGetter(MakeShared<FOptionsDataInteractionHelper>(
			[&BackingValue]() { return FString::SanitizeFloat(BackingValue); },
			nullptr));
		Obj->SetDataDynamicSetter(MakeShared<FOptionsDataInteractionHelper>(
			nullptr,
			[&BackingValue](const FString& InVal) { BackingValue = FCString::Atof(*InVal); }));
		return Obj;
	}
}

// -----------------------------------------------------------------------------
// A. Bug Regressions & Intended Behavior Accuracy
// -----------------------------------------------------------------------------

IMPLEMENT_SIMPLE_AUTOMATION_TEST(
	FCFUISettingsResolutionDependencyTest,
	"CommonFrontendUI.Settings.ResolutionDependencyDisablesBorderless",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)

bool FCFUISettingsResolutionDependencyTest::RunTest(const FString& Parameters)
{
	UCommonFrontendSettingsRegistry* Registry = NewObject<UCommonFrontendSettingsRegistry>();
	if (!TestNotNull(TEXT("SettingsRegistry created"), Registry))
	{
		return false;
	}

	// Locate Resolution setting inside Video tabs.
	UFrontendSettingResolution* FoundResolution = nullptr;
	for (const FFrontendSettingTab& Tab : Registry->Tabs)
	{
		for (UFrontendSettingDef* TabDef : Tab.Settings)
		{
			if (UFrontendSettingResolution* DirectRes = Cast<UFrontendSettingResolution>(TabDef))
			{
				FoundResolution = DirectRes;
				break;
			}
			if (UFrontendSettingCategory* Cat = Cast<UFrontendSettingCategory>(TabDef))
			{
				for (UFrontendSettingDef* Child : Cat->ChildSettings)
				{
					if (UFrontendSettingResolution* Res = Cast<UFrontendSettingResolution>(Child))
					{
						FoundResolution = Res;
						break;
					}
				}
			}
			if (FoundResolution) break;
		}
		if (FoundResolution) break;
	}

	if (!TestNotNull(TEXT("Found Resolution setting in registry"), FoundResolution))
	{
		return false;
	}

	UFrontendSettingCompositeCondition* Composite = Cast<UFrontendSettingCompositeCondition>(FoundResolution->EditCondition);
	if (!TestNotNull(TEXT("Resolution uses composite EditCondition"), Composite))
	{
		return false;
	}

	UFrontendSettingDependency* Dep = nullptr;
	for (UFrontendSettingEditCondition* Cond : Composite->Conditions)
	{
		if (UFrontendSettingDependency* Candidate = Cast<UFrontendSettingDependency>(Cond))
		{
			Dep = Candidate;
			break;
		}
	}

	if (!TestNotNull(TEXT("Found Resolution dependency condition"), Dep))
	{
		return false;
	}

	TestEqual(TEXT("Dependency targets GetFullscreenMode"), Dep->SourceSettingName, FName(TEXT("GetFullscreenMode")));
	TestTrue(TEXT("Borderless mode ('1') is disallowed for Resolution"), Dep->DisallowedValues.Contains(TEXT("1")));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(
	FCFUIOptionHelperLifecycleTest,
	"CommonFrontendUI.OptionsHelper.StringAndTypedLifecycle",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)

bool FCFUIOptionHelperLifecycleTest::RunTest(const FString& Parameters)
{
	FString StrVal = TEXT("High");
	int32 IntVal = 60;
	float FloatVal = 0.75f;
	bool bBoolVal = true;

	FOptionsDataInteractionHelper StrHelper(
		[&StrVal]() { return StrVal; },
		[&StrVal](const FString& V) { StrVal = V; });
	StrHelper.SetValueFromString(TEXT("Ultra"));
	TestEqual(TEXT("FString round-trip"), StrHelper.GetValueAsString(), FString(TEXT("Ultra")));

	FOptionsDataInteractionHelper IntHelper(
		[&IntVal]() { return FString::FromInt(IntVal); },
		[&IntVal](const FString& V) { IntVal = FCString::Atoi(*V); });
	IntHelper.SetValueFromString(TEXT("144"));
	TestEqual(TEXT("int32 round-trip"), IntVal, 144);

	FOptionsDataInteractionHelper FloatHelper(
		[&FloatVal]() { return FString::SanitizeFloat(FloatVal); },
		[&FloatVal](const FString& V) { FloatVal = FCString::Atof(*V); });
	FloatHelper.SetValueFromString(TEXT("0.5"));
	TestEqual(TEXT("float round-trip"), FloatVal, 0.5f);

	FOptionsDataInteractionHelper BoolHelper(
		[&bBoolVal]() { return bBoolVal ? TEXT("true") : TEXT("false"); },
		[&bBoolVal](const FString& V) { bBoolVal = V.Equals(TEXT("true"), ESearchCase::IgnoreCase) || V == TEXT("1"); });
	BoolHelper.SetValueFromString(TEXT("false"));
	TestFalse(TEXT("bool round-trip false"), bBoolVal);

	// Missing UFunction / property path fallback should not crash.
	FOptionsDataInteractionHelper MissingPath(TEXT("NonExistentFunctionOrProp_XYZ"));
	const FString EmptyResult = MissingPath.GetValueAsString();
	MissingPath.SetValueFromString(TEXT("123"));
	TestTrue(TEXT("Missing path safely returns empty string"), EmptyResult.IsEmpty());

	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(
	FCFUISubsystemNullSafetyTest,
	"CommonFrontendUI.Subsystem.NullContextSafety",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)

bool FCFUISubsystemNullSafetyTest::RunTest(const FString& Parameters)
{
	TestNull(TEXT("Get(nullptr) returns nullptr"), UCommonFrontendUI_Subsystem::Get(nullptr));

	UGameInstance* TempGI = NewObject<UGameInstance>();
	UCommonFrontendUI_Subsystem* Subsystem = NewObject<UCommonFrontendUI_Subsystem>(TempGI);
	if (!TestNotNull(TEXT("Subsystem CDO/instance created"), Subsystem))
	{
		return false;
	}

	const FWidgetStackData EmptyStack = Subsystem->GetWidgetStackDataForWidget(nullptr);
	TestFalse(TEXT("Null widget returns invalid stack tag"), EmptyStack.StackTag.IsValid());

	const FUIInputConfig EmptyInput = Subsystem->GetInputConfigForWidget(nullptr);
	TestEqual(TEXT("Null widget returns default input config"), EmptyInput.GetInputMode(), FUIInputConfig().GetInputMode());

	// Optional AssociatedTag overload accepts default empty tag and custom tag safely with no DataConfig.
	AddExpectedError(TEXT("PushChoiceScreenToModalStackAsync: No data config available"), EAutomationExpectedErrorFlags::Contains, 2);
	Subsystem->PushChoiceScreenToModalStackAsync(FText::FromString(TEXT("Title")), FText::FromString(TEXT("Msg")), {}, nullptr);
	Subsystem->PushChoiceScreenToModalStackAsync(FText::FromString(TEXT("Title")), FText::FromString(TEXT("Msg")), {}, nullptr, FGameplayTag());
	return true;
}

// -----------------------------------------------------------------------------
// B. Save Modes: Auto-Save, Non-Auto-Save (Buffered), Hybrid Per-Tab
// -----------------------------------------------------------------------------

IMPLEMENT_SIMPLE_AUTOMATION_TEST(
	FCFUISaveModeAutoSaveTest,
	"CommonFrontendUI.SaveModes.AutoSaveAppliesImmediately",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)

bool FCFUISaveModeAutoSaveTest::RunTest(const FString& Parameters)
{
	float BackingVolume = 0.5f;
	UListDataObjectScalar* MasterVol = MakeScalarSetting(true, BackingVolume, 1.0f, TEXT("MasterVolume"));

	TestTrue(TEXT("Auto-save sets ShouldApplySettingsImmediately"), MasterVol->ShouldApplySettingsImmediately());
	TestFalse(TEXT("Auto-save disables buffering"), MasterVol->GetBufferChanges());

	MasterVol->SetCurrentValueFromSlider(0.8f);
	TestEqual(TEXT("Backing value updated immediately on auto-save"), BackingVolume, 0.8f);
	TestFalse(TEXT("Auto-save leaves no pending buffer"), MasterVol->HasBufferedChanges());
	TestFalse(TEXT("Auto-save item is not dirty after edit"), IsSettingDirty(MasterVol));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(
	FCFUISaveModeBufferedTest,
	"CommonFrontendUI.SaveModes.BufferedNonAutoSaveAndRevert",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)

bool FCFUISaveModeBufferedTest::RunTest(const FString& Parameters)
{
	float BackingQuality = 0.5f;
	UListDataObjectScalar* ShadowQual = MakeScalarSetting(false, BackingQuality, 0.5f, TEXT("ShadowQuality"));

	TestFalse(TEXT("Non-auto-save disables ShouldApplySettingsImmediately"), ShadowQual->ShouldApplySettingsImmediately());
	TestTrue(TEXT("Non-auto-save enables buffering"), ShadowQual->GetBufferChanges());

	// Edit should buffer without mutating the committed backing value.
	ShadowQual->SetCurrentValueFromSlider(0.9f);
	TestEqual(TEXT("Backing value unchanged while buffered"), BackingQuality, 0.5f);
	TestTrue(TEXT("Buffered item reports HasBufferedChanges"), ShadowQual->HasBufferedChanges());
	TestTrue(TEXT("Buffered item reports IsDirty"), IsSettingDirty(ShadowQual));
	TestEqual(TEXT("GetCurrentValue reflects pending buffered edit"), ShadowQual->GetCurrentValue(), 0.9f);

	// Reverting to original value clears dirty state.
	ShadowQual->SetCurrentValueFromSlider(0.5f);
	TestFalse(TEXT("Reverting to committed value clears IsDirty"), IsSettingDirty(ShadowQual));

	// Re-edit and commit flushes to backing value and clears dirty state.
	ShadowQual->SetCurrentValueFromSlider(0.25f);
	TestTrue(TEXT("Re-edited buffered item is dirty"), IsSettingDirty(ShadowQual));
	ShadowQual->CommitBufferedChanges();
	TestEqual(TEXT("CommitBufferedChanges flushed backing value"), BackingQuality, 0.25f);
	TestFalse(TEXT("CommitBufferedChanges clears HasBufferedChanges"), ShadowQual->HasBufferedChanges());
	TestFalse(TEXT("CommitBufferedChanges clears IsDirty"), IsSettingDirty(ShadowQual));

	// Edit and ClearBufferedChanges discards cleanly.
	ShadowQual->SetCurrentValueFromSlider(1.0f);
	ShadowQual->ClearBufferedChanges();
	TestEqual(TEXT("ClearBufferedChanges leaves backing untouched"), BackingQuality, 0.25f);
	TestFalse(TEXT("ClearBufferedChanges clears IsDirty"), IsSettingDirty(ShadowQual));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(
	FCFUISaveModeHybridPerTabTest,
	"CommonFrontendUI.SaveModes.HybridPerTabIsolation",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)

bool FCFUISaveModeHybridPerTabTest::RunTest(const FString& Parameters)
{
	float BackingVolume = 0.6f;
	float BackingGamma = 0.5f;

	// One tab containing BOTH an auto-save setting and a buffered setting.
	UListDataObjectScalar* AutoSaveVolume = MakeScalarSetting(true, BackingVolume, 1.0f, TEXT("Tab_Volume"));
	UListDataObjectScalar* BufferedGamma = MakeScalarSetting(false, BackingGamma, 0.5f, TEXT("Tab_Gamma"));

	// 1. Edit buffered setting first -> only buffered item is dirty.
	BufferedGamma->SetCurrentValueFromSlider(0.85f);
	TestTrue(TEXT("Buffered item is dirty"), IsSettingDirty(BufferedGamma));
	TestFalse(TEXT("Auto-save item stays clean"), IsSettingDirty(AutoSaveVolume));

	// 2. Edit auto-save setting on the same tab -> applies immediately WITHOUT wiping or committing buffered item.
	AutoSaveVolume->SetCurrentValueFromSlider(0.2f);
	TestEqual(TEXT("Auto-save applied immediately"), BackingVolume, 0.2f);
	TestEqual(TEXT("Buffered backing value still untouched"), BackingGamma, 0.5f);
	TestTrue(TEXT("Buffered item still dirty with pending value"), IsSettingDirty(BufferedGamma));
	TestEqual(TEXT("Buffered item retained pending value"), BufferedGamma->GetCurrentValue(), 0.85f);

	// 3. Discarding buffered item does NOT roll back the auto-saved item.
	BufferedGamma->ClearBufferedChanges();
	TestEqual(TEXT("Discarded buffered item restored to 0.5"), BufferedGamma->GetCurrentValue(), 0.5f);
	TestEqual(TEXT("Auto-saved item remains at 0.2"), BackingVolume, 0.2f);

	// 4. Editing and committing buffered item leaves auto-save item intact.
	BufferedGamma->SetCurrentValueFromSlider(0.7f);
	BufferedGamma->CommitBufferedChanges();
	TestEqual(TEXT("Committed buffered item updated to 0.7"), BackingGamma, 0.7f);
	TestEqual(TEXT("Auto-saved item still 0.2"), BackingVolume, 0.2f);
	return true;
}

// -----------------------------------------------------------------------------
// C. Performance Benchmarks
// -----------------------------------------------------------------------------

IMPLEMENT_SIMPLE_AUTOMATION_TEST(
	FCFUIPerformanceProfileTest,
	"CommonFrontendUI.Profile.OptionsHelperAndDirtyScan",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)

bool FCFUIPerformanceProfileTest::RunTest(const FString& Parameters)
{
	constexpr int32 HelperIterations = 10000;
	constexpr int32 TabScanIterations = 1000;

	// 1. Direct lambda getter/setter round-trips.
	float TestFloat = 0.5f;
	FOptionsDataInteractionHelper LambdaGet([&TestFloat]() { return FString::SanitizeFloat(TestFloat); }, nullptr);
	FOptionsDataInteractionHelper LambdaSet(nullptr, [&TestFloat](const FString& V) { TestFloat = FCString::Atof(*V); });

	const double LambdaStart = FPlatformTime::Seconds();
	for (int32 i = 0; i < HelperIterations; ++i)
	{
		LambdaSet.SetValueFromString(TEXT("0.75"));
		const FString Out = LambdaGet.GetValueAsString();
		(void)Out;
	}
	const double LambdaMs = (FPlatformTime::Seconds() - LambdaStart) * 1000.0;

	// 2. Hybrid tab dirty-scan + commit pass across 20 mixed settings.
	TArray<float> BackingValues;
	BackingValues.Init(0.5f, 20);
	TArray<UListDataObjectScalar*> TabItems;
	for (int32 i = 0; i < 20; ++i)
	{
		const bool bAutoSave = (i % 2 == 0);
		TabItems.Add(MakeScalarSetting(bAutoSave, BackingValues[i], 0.5f, *FString::Printf(TEXT("PerfItem_%d"), i)));
	}

	const double ScanStart = FPlatformTime::Seconds();
	int32 DirtyCount = 0;
	for (int32 Pass = 0; Pass < TabScanIterations; ++Pass)
	{
		for (int32 i = 0; i < TabItems.Num(); ++i)
		{
			TabItems[i]->SetCurrentValueFromSlider((Pass % 2 == 0) ? 0.8f : 0.3f);
			if (IsSettingDirty(TabItems[i]))
			{
				++DirtyCount;
			}
		}
		for (UListDataObjectScalar* Item : TabItems)
		{
			if (Item->HasBufferedChanges())
			{
				Item->CommitBufferedChanges();
			}
		}
	}
	const double ScanMs = (FPlatformTime::Seconds() - ScanStart) * 1000.0;

	AddInfo(FString::Printf(
		TEXT("[CFUI Performance Profile]\n  Lambda Helper (%d set+get round-trips): %.2f ms\n  Hybrid Tab Scan+Commit (%d passes x 20 mixed items): %.2f ms (dirty checks matched: %d)"),
		HelperIterations, LambdaMs, TabScanIterations, ScanMs, DirtyCount));

	TestEqual(TEXT("Exact dirty count for 10 buffered items x 1000 passes"), DirtyCount, 10 * TabScanIterations);
	return true;
}

#endif
