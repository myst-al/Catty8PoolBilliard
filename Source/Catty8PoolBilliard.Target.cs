// Copyright Catty8 Pool Billiard.

using UnrealBuildTool;
using System.Collections.Generic;

public class Catty8PoolBilliardTarget : TargetRules
{
	public Catty8PoolBilliardTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		DefaultBuildSettings = BuildSettingsVersion.V6;
		IncludeOrderVersion = EngineIncludeOrderVersion.Latest;

		ExtraModuleNames.Add("Catty8PoolBilliard");
	}
}
