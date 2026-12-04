// Fill out your copyright notice in the Description page of Project Settings.


#include "multiplayer_tutorial/Public/NetRoleMarker.h"

#include "Components/StaticMeshComponent.h"
#include "Components/TextRenderComponent.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "NetRoleVisualizerComponent.h"


// Sets default values
ANetRoleMarker::ANetRoleMarker()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	SetRootComponent(Mesh);
	Mesh->SetMobility(EComponentMobility::Movable);
	Mesh->SetSimulatePhysics(true);
	
	TextRender = CreateDefaultSubobject<UTextRenderComponent>(TEXT("TextRender"));
	TextRender->SetupAttachment(Mesh);
	TextRender->SetWorldSize(42);
	TextRender->SetHorizontalAlignment(EHTA_Center);
	
	NetRoleVisualizer = CreateDefaultSubobject<UNetRoleVisualizerComponent>(TEXT("NetRoleVisualizer"));
}

// Called when the game starts or when spawned
void ANetRoleMarker::BeginPlay()
{
	Super::BeginPlay();
	
	check(Mesh);
	check(TextRender);
}

// Called every frame
void ANetRoleMarker::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}