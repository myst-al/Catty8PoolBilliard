// Copyright Catty8 Pool Billiard.

#pragma once

#include "CoreMinimal.h"
#include "Modules/ModuleManager.h"
#include "Logging/LogMacros.h"

/**
 * Catty8 Pool Billiard primary game module.
 * Game-wide log categories are declared here and defined in the .cpp.
 */

DECLARE_LOG_CATEGORY_EXTERN(LogCatty8, Log, All);
DECLARE_LOG_CATEGORY_EXTERN(LogCatty8Physics, Log, All);
DECLARE_LOG_CATEGORY_EXTERN(LogCatty8AI, Log, All);
DECLARE_LOG_CATEGORY_EXTERN(LogCatty8Pet, Log, All);

class FCatty8PoolBilliardModule : public FDefaultGameModuleImpl
{
public:
	virtual void StartupModule() override;
	virtual void ShutdownModule() override;
};
