// Copyright Catty8 Pool Billiard.

#include "Catty8PoolBilliard.h"

DEFINE_LOG_CATEGORY(LogCatty8);
DEFINE_LOG_CATEGORY(LogCatty8Physics);
DEFINE_LOG_CATEGORY(LogCatty8AI);
DEFINE_LOG_CATEGORY(LogCatty8Pet);

void FCatty8PoolBilliardModule::StartupModule()
{
	UE_LOG(LogCatty8, Log, TEXT("Catty8PoolBilliard module started."));
}

void FCatty8PoolBilliardModule::ShutdownModule()
{
	UE_LOG(LogCatty8, Log, TEXT("Catty8PoolBilliard module shutdown."));
}

IMPLEMENT_PRIMARY_GAME_MODULE(FCatty8PoolBilliardModule, Catty8PoolBilliard, "Catty8PoolBilliard");
