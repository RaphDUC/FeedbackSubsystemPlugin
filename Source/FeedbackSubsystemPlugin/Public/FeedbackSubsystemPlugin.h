// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "Modules/ModuleManager.h"

/**
 * The module class for the FeedbackSubsystemPlugin.
 * It handles the startup and shutdown of the module.
 */
class FFeedbackSubsystemPluginModule : public IModuleInterface
{
public:

	/** IModuleInterface implementation */
	
	/**
	 * Called when the module is loaded into memory.
	 * Use this to initialize any module-specific resources or register delegates.
	 */
	virtual void StartupModule() override;

	/**
	 * Called when the module is potentially unloaded.
	 * Use this to clean up resources or unregister delegates.
	 */
	virtual void ShutdownModule() override;
};
