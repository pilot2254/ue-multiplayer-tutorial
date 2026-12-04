// Fill out your copyright notice in the Description page of Project Settings.


#include "multiplayer_tutorial/Public/NetRoleMarker.h"

#include "Components/StaticMeshComponent.h"
#include "Components/TextRenderComponent.h"
#include "Materials/MaterialInstanceDynamic.h"


// Sets default values
ANetRoleMarker::ANetRoleMarker()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	Mesh = CreateDefaultSubobject<UStaticMeshComponent>("Mesh");
	SetRootComponent(Mesh);
	Mesh->SetMobility(EComponentMobility::Movable);
	Mesh->SetSimulatePhysics(true);
	
	TextRender = CreateDefaultSubobject<UTextRenderComponent>("TextRender");
	TextRender->SetupAttachment(Mesh);
	TextRender->SetWorldSize(42);
	TextRender->SetHorizontalAlignment(EHTA_Center);
}

// Called when the game starts or when spawned
void ANetRoleMarker::BeginPlay()
{
	Super::BeginPlay();
	
	check(Mesh);
	check(TextRender);
	
	EnsureMaterial();
	VisualizeHasAuthority();
}

// Called every frame
void ANetRoleMarker::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void ANetRoleMarker::VisualizeHasAuthority()
{
	if (HasAuthority())
	{
		Visualize(FText::FromString("Has Authority"), FColor::Green);
	}
	else
	{
		Visualize(FText::FromString("Doesnt have Authority"), FColor::Red);
	}
}

void ANetRoleMarker::EnsureMaterial()
{
	if (MeshMaterial) return;
	
	UMaterialInterface* BaseMat = Mesh->GetMaterial(0);
	if (!BaseMat) return;
	
	MeshMaterial = UMaterialInstanceDynamic::Create(BaseMat, this);
	Mesh->SetMaterial(0, MeshMaterial);
}

void ANetRoleMarker::Visualize(FText Text, FColor Color)
{
	if (TextRender)
	{
		TextRender->SetText(Text);
		TextRender->SetTextRenderColor(Color);
	}
	
	if (MeshMaterial)
	{
		MeshMaterial->SetVectorParameterValue(FName("Paint Tint"), Color.ReinterpretAsLinear());
	}
}

