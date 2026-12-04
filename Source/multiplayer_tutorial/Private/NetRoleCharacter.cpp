// Fill out your copyright notice in the Description page of Project Settings.


#include "NetRoleCharacter.h"

#include "NetRoleVisualizerComponent.h"
#include "Components/TextRenderComponent.h"


// Sets default values
ANetRoleCharacter::ANetRoleCharacter()
{
	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	TextRender = CreateDefaultSubobject<UTextRenderComponent>(TEXT("TextRender"));
	TextRender->SetupAttachment(GetMesh());
	TextRender->SetWorldSize(42);
	TextRender->SetHorizontalAlignment(EHTA_Center);
	
	NetRoleVisualizer = CreateDefaultSubobject<UNetRoleVisualizerComponent>(TEXT("NetRoleVisualizer"));
}

// Called when the game starts or when spawned
void ANetRoleCharacter::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ANetRoleCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

// Called to bind functionality to input
void ANetRoleCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
}

