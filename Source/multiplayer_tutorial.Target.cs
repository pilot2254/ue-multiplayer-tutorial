// Fill out your copyright notice in the Description page of Project Settings.

using UnrealBuildTool;
using System.Collections.Generic;

public class multiplayer_tutorialTarget : TargetRules
{
	public multiplayer_tutorialTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		DefaultBuildSettings = BuildSettingsVersion.V7;

		ExtraModuleNames.AddRange( new string[] { "multiplayer_tutorial" } );
		
		IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_8;
	}
}
