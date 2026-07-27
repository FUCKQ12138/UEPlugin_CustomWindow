// Copyright Epic Games, Inc. All Rights Reserved.

#include "CustomWindow.h"
#include "WindowManager.h"

#define LOCTEXT_NAMESPACE "FCustomWindowModule"

static UWindowManager* GlobalWindowManager = nullptr;

void FCustomWindowModule::StartupModule()
{
	GlobalWindowManager = NewObject<UWindowManager>();
	GlobalWindowManager->AddToRoot();
}

void FCustomWindowModule::ShutdownModule()
{
	if (GlobalWindowManager)
	{
		GlobalWindowManager->DestroyAllWindows();
		GlobalWindowManager->RemoveFromRoot();
		GlobalWindowManager = nullptr;
	}
}

UWindowManager* FCustomWindowModule::GetWindowManager()
{
	return GlobalWindowManager;
}

#undef LOCTEXT_NAMESPACE
	
IMPLEMENT_MODULE(FCustomWindowModule, CustomWindow)