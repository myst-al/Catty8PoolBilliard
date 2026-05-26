// Copyright Catty8 Pool Billiard.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BilliardTable.generated.h"

class UStaticMeshComponent;
class USceneComponent;
class ABilliardPocket;
class ABilliardBall;

/**
 * The pool table. Owns the playfield mesh, cushion meshes, six pockets,
 * and the rack of spawn anchors used to place balls for a break.
 *
 * The cushions are static-mesh children with a high-restitution physical material;
 * the pockets are ChildActor components hosting ABilliardPocket.
 */
UCLASS(Blueprintable)
class CATTY8POOLBILLIARD_API ABilliardTable : public AActor
{
	GENERATED_BODY()

public:
	ABilliardTable();

	/** World location of the cue ball spawn (head spot). */
	UFUNCTION(BlueprintPure, Category = "Pool|Table")
	FVector GetCueBallSpawn() const;

	/** World locations for the 15 object balls in standard 8-ball rack order. */
	UFUNCTION(BlueprintPure, Category = "Pool|Table")
	void GetRackSpawnLocations(TArray<FVector>& OutLocations) const;

	UFUNCTION(BlueprintPure, Category = "Pool|Table")
	const TArray<ABilliardPocket*>& GetPockets() const { return CachedPockets; }

protected:
	virtual void PostInitializeComponents() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USceneComponent> TableRoot;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> PlayfieldMesh;

	/** Anchor where the cue ball starts; placed in BP. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USceneComponent> CueBallSpawn;

	/** Anchors for the 15 object balls; placed in BP, ordered to match standard 8-ball racks. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TArray<TObjectPtr<USceneComponent>> RackAnchors;

	/** Populated in PostInitializeComponents from ChildActorComponents. */
	UPROPERTY(BlueprintReadOnly, Category = "Pool|Table")
	TArray<TObjectPtr<ABilliardPocket>> CachedPockets;
};
