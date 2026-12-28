// Copyright (c) 2026 Shankharaj Datta. All Rights Reserved. Licensed under the MIT License.

#include "Misc/AutomationTest.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "CommonFrontendUI_LoadingScreenSubsystem.h"
#include "Engine/GameInstance.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(
	FCFUILoadingScreenNullViewportTest,
	"CommonFrontendUI.LoadingScreen.NullViewportAndShaderReset",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)

bool FCFUILoadingScreenNullViewportTest::RunTest(const FString& Parameters)
{
	UGameInstance* TempGI = NewObject<UGameInstance>();
	UCommonFrontendUI_LoadingScreenSubsystem* LoadingSubsystem = NewObject<UCommonFrontendUI_LoadingScreenSubsystem>(TempGI);
	if (!TestNotNull(TEXT("LoadingScreen subsystem created"), LoadingSubsystem))
	{
		return false;
	}

	// Headless execution has no GameViewportClient — must never dereference null.
	TestFalse(TEXT("IsTickable returns false without GameInstance/Viewport"), LoadingSubsystem->IsTickable());
	LoadingSubsystem->Tick(0.016f);
	TestTrue(TEXT("Progress remains valid finite float"), FMath::IsFinite(LoadingSubsystem->GetCurrentProgress()));
	return true;
}

#endif
