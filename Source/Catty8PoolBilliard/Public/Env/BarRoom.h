// Copyright Catty8 Pool Billiard.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BarRoom.generated.h"

class USceneComponent;
class UStaticMeshComponent;
class UPointLightComponent;

/**
 * Procedural bar room that surrounds the pool table.
 *
 * Spawned by ACatty8GameMode on BeginPlay so any level becomes a playable scene
 * without having to author a level by hand. Everything is built from engine
 * primitives (Cube, Cylinder, Sphere) in the constructor.
 */
UCLASS(Blueprintable)
class CATTY8POOLBILLIARD_API ABarRoom : public AActor
{
	GENERATED_BODY()

public:
	ABarRoom();

	/** Spawn extra runtime-only props (bottles on the bar, etc) that depend on world. */
	virtual void BeginPlay() override;

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USceneComponent> RoomRoot;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> Floor;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> Ceiling;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TArray<TObjectPtr<UStaticMeshComponent>> Walls;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> BarCounter;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TArray<TObjectPtr<UStaticMeshComponent>> BarStools;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TArray<TObjectPtr<UStaticMeshComponent>> Bottles;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> NeonSign;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TArray<TObjectPtr<UPointLightComponent>> AmbientLights;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UPointLightComponent> NeonLight;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UPointLightComponent> TableLight;

private:
	/** Helpers to keep the constructor readable. */
	UStaticMeshComponent* MakeMeshComp(FName Name, UStaticMesh* Mesh, FVector Location, FVector Scale, FLinearColor Tint = FLinearColor::White);
	UPointLightComponent* MakePointLight(FName Name, FVector Location, FLinearColor Color, float Intensity, float AttenuationRadius);
};
