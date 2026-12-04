// Fill out your copyright notice in the Description page of Project Settings.

using UnrealBuildTool;
using System.Collections.Generic;

public class multiplayer_tutorialEditorTarget : TargetRules
{
	public multiplayer_tutorialEditorTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		DefaultBuildSettings = BuildSettingsVersion.V7;

		ExtraModuleNames.AddRange( new string[] { "multiplayer_tutorial" } );

		IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_8;
	}
}
