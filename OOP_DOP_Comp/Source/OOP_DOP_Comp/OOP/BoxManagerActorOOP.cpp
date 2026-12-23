// Fill out your copyright notice in the Description page of Project Settings.


#include "BoxManagerActorOOP.h"

#include "BoxActorOOP.h"

// Sets default values
ABoxManagerActorOOP::ABoxManagerActorOOP()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void ABoxManagerActorOOP::BeginPlay()
{
	Super::BeginPlay();
	
}

void ABoxManagerActorOOP::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	BoxActorsArray.Empty();
	Super::EndPlay(EndPlayReason);
}

// Called every frame
void ABoxManagerActorOOP::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	for(const auto Box : BoxActorsArray)
	{
		if (Box->DoesNeedLocationTargetUpdate())
		{
			FVector NewLocation = GetRandomLocationInRadius(10000.0f);
			Box->SetNewLocationTarget(NewLocation);
		}
		if (Box->DoesNeedRotationTargetUpdate())
		{
			FRotator NewRotation = GenerateRandomRotation();
			Box->SetNewRotationTarget(NewRotation);
		}
		if (Box->DoesNeedScaleTargetUpdate())
		{
			FVector NewScale = GetRandomScale();
			Box->SetNewScaleTarget(NewScale);
		}
		Box->MoveTowardsTarget(DeltaTime);
		Box->RotateTowardsTarget(DeltaTime);
		Box->ScaleTowardsTarget(DeltaTime);
	}
}

FVector ABoxManagerActorOOP::GetRandomLocationInRadius(const float Radius)
{
	return FMath::VRand() * (Radius * FMath::Pow(FMath::FRand(), 1.0f / 3.0f));
}

FRotator ABoxManagerActorOOP::GenerateRandomRotation()
{
	return FRotator(
		FMath::FRandRange(-180.0f, 180.0f), // Pitch
		FMath::FRandRange(-180.0f, 180.0f), // Yaw
		FMath::FRandRange(-180.0f, 180.0f)  // Roll
	);
}

FVector ABoxManagerActorOOP::GetRandomScale()
{
	return FVector(
		FMath::FRandRange(0.5f, 2.0f), // X
		FMath::FRandRange(0.5f, 2.0f), // Y
		FMath::FRandRange(0.5f, 2.0f)  // Z
	);
}

void ABoxManagerActorOOP::SpawnBoxes(const int32 NumberOfBoxes,const float MovementSpeed, const float RotationSpeed, const float ScaleSpeed)
{
	for (int i = 0; i < NumberOfBoxes; i++)
	{
		BoxActorsArray.Add(GetWorld()->SpawnActor<ABoxActorOOP>(ABoxActorOOP::StaticClass()));
		BoxActorsArray.Last()->SetNewLocationTarget(GetRandomLocationInRadius(10000.0f));
		BoxActorsArray.Last()->SetNewRotationTarget(GenerateRandomRotation());
		BoxActorsArray.Last()->SetNewScaleTarget(GetRandomScale());
		BoxActorsArray.Last()->SetMoveSpeed(MovementSpeed);
		BoxActorsArray.Last()->SetRotationSpeed(RotationSpeed);
		BoxActorsArray.Last()->SetScaleSpeed(ScaleSpeed);
	}
}
