// Copyright Catty8 Pool Billiard.

#include "Billiard/BilliardPocket.h"
#include "Billiard/BilliardBall.h"
#include "Components/SphereComponent.h"
#include "Catty8PoolBilliard.h"

ABilliardPocket::ABilliardPocket()
{
	PrimaryActorTick.bCanEverTick = false;
	bReplicates = false;

	DetectionVolume = CreateDefaultSubobject<USphereComponent>(TEXT("DetectionVolume"));
	SetRootComponent(DetectionVolume);
	DetectionVolume->InitSphereRadius(6.f);
	DetectionVolume->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	DetectionVolume->SetCollisionResponseToAllChannels(ECR_Ignore);
	DetectionVolume->SetCollisionResponseToChannel(ECC_PhysicsBody, ECR_Overlap);
	DetectionVolume->SetGenerateOverlapEvents(true);
}

void ABilliardPocket::BeginPlay()
{
	Super::BeginPlay();
	if (HasAuthority() && DetectionVolume)
	{
		DetectionVolume->OnComponentBeginOverlap.AddDynamic(this, &ABilliardPocket::HandleBeginOverlap);
	}
}

void ABilliardPocket::HandleBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& Sweep)
{
	if (!HasAuthority()) { return; }

	ABilliardBall* Ball = Cast<ABilliardBall>(OtherActor);
	if (!Ball || !OtherComp) { return; }

	const FVector ToPocket = (GetActorLocation() - Ball->GetActorLocation()).GetSafeNormal();
	const FVector Velocity = OtherComp->GetPhysicsLinearVelocity();
	const float Ingress = FVector::DotProduct(Velocity, ToPocket);

	if (Ingress < MinIngressSpeed)
	{
		UE_LOG(LogCatty8Physics, Verbose, TEXT("Pocket %s: rejected grazing ball %s (ingress=%.1f cm/s)"),
			*GetName(), *Ball->GetName(), Ingress);
		return;
	}

	Ball->Pocket();
}
