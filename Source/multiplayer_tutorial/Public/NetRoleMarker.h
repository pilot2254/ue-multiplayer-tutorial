// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "NetRoleMarker.generated.h"

class UStaticMeshComponent;
class UTextRenderComponent;
class UMaterialInstanceDynamic;

UCLASS()
class MULTIPLAYER_TUTORIAL_API ANetRoleMarker : public AActor
{
	GENERATED_BODY()

public:
	ANetRoleMarker();

protected:
	virtual void BeginPlay() override;

public:
	virtual void Tick(float DeltaTime) override;
	
public:
	void VisualizeHasAuthority();
	
private:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta=(AllowPrivateAccess=true))
	TObjectPtr<UStaticMeshComponent> Mesh;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta=(AllowPrivateAccess=true))
	TObjectPtr<UTextRenderComponent> TextRender;
	
	UPROPERTY()
	TObjectPtr<UMaterialInstanceDynamic> MeshMaterial;
	
private:
	void EnsureMaterial();
	void Visualize(FText Text, FColor Color);
};
