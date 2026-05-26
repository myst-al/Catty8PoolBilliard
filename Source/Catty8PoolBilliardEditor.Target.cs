// Copyright Catty8 Pool Billiard.

using UnrealBuildTool;
using System.Collections.Generic;

public class Catty8PoolBilliardEditorTarget : TargetRules
{
	public Catty8PoolBilliardEditorTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		DefaultBuildSettings = BuildSettingsVersion.V6;
		IncludeOrderVersion = EngineIncludeOrderVersion.Latest;

		ExtraModuleNames.Add("Catty8PoolBilliard");
	}
}
