// Fill out your copyright notice in the Description page of Project Settings.


#include "NetRoleVisualizerComponent.h"

#include "Components/StaticMeshComponent.h"
#include "Components/TextRenderComponent.h"
#include "Materials/MaterialInstanceDynamic.h"

// Sets default values for this component's properties
UNetRoleVisualizerComponent::UNetRoleVisualizerComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	NetRoleColors = {
		{ROLE_Authority, FColor::Red},
		{ROLE_AutonomousProxy, FColor::Green},
		{ROLE_SimulatedProxy, FColor::Blue},
		{ROLE_None, FColor::White},
	};
}


// Called when the game starts
void UNetRoleVisualizerComponent::BeginPlay()
{
	Super::BeginPlay();
	
	Mesh = GetOwner()->FindComponentByClass<UStaticMeshComponent>();
	check(Mesh);
	
	TextRender = GetOwner()->FindComponentByClass<UTextRenderComponent>();
	check(TextRender);

	EnsureMaterial();
	VisualizeLocalNetRole();
}


// Called every frame
void UNetRoleVisualizerComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

void UNetRoleVisualizerComponent::VisualizeLocalNetRole()
{
	const ENetRole NetRole = GetOwner()->GetLocalRole();
	const FColor* Color = NetRoleColors.Find(NetRole);
	
	if (!Color) return;
	
	Visualize(NetRoleToText(NetRole), *Color);
}

void UNetRoleVisualizerComponent::EnsureMaterial()
{
	if (MeshMaterial0) return;
	
	UMaterialInterface* BaseMat0 = Mesh->GetMaterial(0);
	if (!BaseMat0) return;
	
	MeshMaterial0 = UMaterialInstanceDynamic::Create(BaseMat0, this);
	Mesh->SetMaterial(0, MeshMaterial0);
	
	if (MeshMaterial0) return;
	
	
	//
	
	
	UMaterialInterface* BaseMat1 = Mesh->GetMaterial(0);
	if (!BaseMat1) return;
	
	MeshMaterial1 = UMaterialInstanceDynamic::Create(BaseMat1, this);
	Mesh->SetMaterial(1, MeshMaterial1);
}

void UNetRoleVisualizerComponent::Visualize(FText Text, FColor Color)
{
	if (TextRender)
	{
		TextRender->SetText(Text);
		TextRender->SetTextRenderColor(Color);
	}
	
	if (MeshMaterial0)
	{
		MeshMaterial0->SetVectorParameterValue(FName("Paint Tint"), Color.ReinterpretAsLinear());
	}
	
	if (MeshMaterial1)
	{
		MeshMaterial1->SetVectorParameterValue(FName("Paint Tint"), Color.ReinterpretAsLinear());
	}
}

FText UNetRoleVisualizerComponent::NetRoleToText(ENetRole Role)
{
	const FString EnumString = StaticEnum<ENetRole>()->GetNameStringByValue((int64)Role);
	return FText::FromString(EnumString);
}

