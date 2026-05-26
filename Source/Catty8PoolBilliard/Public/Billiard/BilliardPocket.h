// Copyright Catty8 Pool Billiard.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BilliardPocket.generated.h"

class USphereComponent;
class ABilliardBall;

/**
 * Detection volume placed at each of the six pockets. Validates that a ball
 * is *entering* the pocket (vs grazing the rim) before declaring a pocket event.
 *
 * The pocket itself does not "destroy" the ball — it calls Ball->Pocket(), which
 * is server-authoritative and broadcasts to the GameMode for rule evaluation.
 */
UCLASS(Blueprintable)
class CATTY8POOLBILLIARD_API ABilliardPocket : public AActor
{
	GENERATED_BODY()

public:
	ABilliardPocket();

protected:
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USphereComponent> DetectionVolume;

	/** Minimum speed (cm/s) at which a ball must be moving into the pocket to count. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Pool|Pocket")
	float MinIngressSpeed = 5.f;

	UFUNCTION()
	void HandleBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& Sweep);
};
