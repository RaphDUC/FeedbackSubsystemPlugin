// Copyright Epic Games, Inc. All Rights Reserved.

#include "FeedbackSubsystemPlugin.h"

#define LOCTEXT_NAMESPACE "FFeedbackSubsystemPluginModule"

/**
 * Called right after the module DLL has been loaded and the module object has been created.
 * This is the place to perform module initialization.
 */
void FFeedbackSubsystemPluginModule::StartupModule()
{
	// This code will execute after your module is loaded into memory; the exact timing is specified in the .uplugin file per-module
}

/**
 * Called before the module is unloaded, right before the module object is destroyed.
 * This is the place to clean up module resources.
 */
void FFeedbackSubsystemPluginModule::ShutdownModule()
{
	// This function may be called during shutdown to clean up your module.  For modules that support dynamic reloading,
	// we call this function before unloading the module.
}

#undef LOCTEXT_NAMESPACE
	
IMPLEMENT_MODULE(FFeedbackSubsystemPluginModule, FeedbackSubsystemPlugin)