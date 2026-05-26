// Copyright Catty8 Pool Billiard.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "AI/CatTypes.h"
#include "CatSizeProfile.generated.h"

class USkeletalMesh;
class UAnimInstance;
class UPhysicalMaterial;

/**
 * Tuning data for a cat body type (Kitten / YoungCat / AdultCat / Chonk).
 * Drives mass, damping, mesh, physical material, and "ball rejection" behaviour.
 */
UCLASS(BlueprintType)
class CATTY8POOLBILLIARD_API UCatSizeProfile : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Catty8|Cat|Identity")
	ECatSize SizeEnum = ECatSize::AdultCat;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Catty8|Cat|Physics")
	float MassScale = 1.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Catty8|Cat|Physics")
	float LinearDamping = 1.5f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Catty8|Cat|Physics")
	float AngularDamping = 2.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Catty8|Cat|Physics")
	TSoftObjectPtr<UPhysicalMaterial> PhysicalMaterial;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Catty8|Cat|Visuals")
	TSoftObjectPtr<USkeletalMesh> SkeletalMesh;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Catty8|Cat|Visuals")
	TSoftClassPtr<UAnimInstance> AnimInstanceClass;

	/** True for Chonk: apply a strong impulse back into the ball on impact. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Catty8|Cat|Physics")
	bool bRejectsBallImpulse = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Catty8|Cat|Physics",
		meta = (EditCondition = "bRejectsBallImpulse"))
	float BallRejectionImpulseMagnitude = 50000.f;
};
