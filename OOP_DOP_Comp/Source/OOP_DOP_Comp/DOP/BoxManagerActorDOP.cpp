// Fill out your copyright notice in the Description page of Project Settings.


#include "BoxManagerActorDOP.h"

#include "Components/InstancedStaticMeshComponent.h"

// Sets default values
ABoxManagerActorDOP::ABoxManagerActorDOP()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

// Called when the game starts or when spawned
void ABoxManagerActorDOP::BeginPlay()
{
	Super::BeginPlay();
}

void ABoxManagerActorDOP::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	BoxesDOP.Empty();
	Super::EndPlay(EndPlayReason);
}

// Called every frame
void ABoxManagerActorDOP::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	for (int i = 0; i < BoxesDOP.Num(); i++)
	{
		if (DoesNeedLocationTargetUpdate(i))
		{
			TargetLocations[i] = GetRandomLocationInRadius(10000.0f);
		}
		if (DoesNeedRotationTargetUpdate(i))
		{
			TargetRotations[i] = GenerateRandomRotation();
		}
		if (DoesNeedScaleTargetUpdate(i))
		{
			TargetScales[i] = GetRandomScale();
		}
		MoveTowardsTarget(i, DeltaTime);
		RotateTowardsTarget(i, DeltaTime);
		ScaleTowardsTarget(i, DeltaTime);
	}
}

FVector ABoxManagerActorDOP::GetRandomLocationInRadius(const float Radius)
{
	return FMath::VRand() * (Radius * FMath::Pow(FMath::FRand(), 1.0f / 3.0f));
}

FRotator ABoxManagerActorDOP::GenerateRandomRotation()
{
	return FRotator(
		FMath::FRandRange(-180.0f, 180.0f), // Pitch
		FMath::FRandRange(-180.0f, 180.0f), // Yaw
		FMath::FRandRange(-180.0f, 180.0f)  // Roll
	);
}

FVector ABoxManagerActorDOP::GetRandomScale()
{
	return FVector(
		FMath::FRandRange(0.5f, 2.0f), // X
		FMath::FRandRange(0.5f, 2.0f), // Y
		FMath::FRandRange(0.5f, 2.0f)  // Z
	);
}

bool ABoxManagerActorDOP::DoesNeedLocationTargetUpdate(int32 Index) const
{
	float dist = FVector::Dist(CurrentLocations[Index], TargetLocations[Index]);
	return dist < DistanceThreshold;
}

bool ABoxManagerActorDOP::DoesNeedRotationTargetUpdate(int32 Index) const
{
	float dist = CurrentRotations[Index].GetManhattanDistance(TargetRotations[Index]);
	return dist < RotationThreshold;
}

bool ABoxManagerActorDOP::DoesNeedScaleTargetUpdate(int32 Index) const
{
	float dist = FVector::Dist(CurrentScales[Index], TargetScales[Index]);
	return dist < ScaleThreshold;
}

void ABoxManagerActorDOP::MoveTowardsTarget(int32 Index, float DeltaTime)
{
	CurrentLocations[Index] = FMath::VInterpTo(CurrentLocations[Index],	TargetLocations[Index],	DeltaTime,	MoveSpeed);
	BoxesDOP[Index]->SetActorLocation(CurrentLocations[Index]);
}

void ABoxManagerActorDOP::RotateTowardsTarget(int32 Index, float DeltaTime)
{
	CurrentRotations[Index] = FMath::RInterpConstantTo(CurrentRotations[Index],	TargetRotations[Index],	DeltaTime, RotationSpeed);
	BoxesDOP[Index]->SetActorRotation(CurrentRotations[Index]);
}

void ABoxManagerActorDOP::ScaleTowardsTarget(int32 Index, float DeltaTime)
{
	CurrentScales[Index] = FMath::VInterpConstantTo(CurrentScales[Index], TargetScales[Index], DeltaTime, ScaleSpeed);
	BoxesDOP[Index]->SetActorScale3D(CurrentScales[Index]);
}

void ABoxManagerActorDOP::SpawnBoxes(const int32 NumberOfBoxes, const float InMovementSpeed, const float InRotationSpeed, const float InScaleSpeed)
{
	
	MoveSpeed = InMovementSpeed;
	RotationSpeed = InRotationSpeed;
	ScaleSpeed = InScaleSpeed;

	CurrentLocations.Reserve(NumberOfBoxes);
	CurrentRotations.Reserve(NumberOfBoxes);
	CurrentScales.Reserve(NumberOfBoxes);

	TargetLocations.Reserve(NumberOfBoxes);
	TargetRotations.Reserve(NumberOfBoxes);
	TargetScales.Reserve(NumberOfBoxes);
	
	BoxesDOP.Reserve(NumberOfBoxes);
	
	for (int32 i = 0; i < NumberOfBoxes; i++)
	{
		
		 BoxesDOP.Add(GetWorld()->SpawnActor<ABoxActorDOP>(ABoxActorDOP::StaticClass()));
				
		TargetLocations.Add(FVector(0,0,0));
		CurrentLocations.Add(FVector());
		
		TargetRotations.Add(FRotator(0,0,0));
		CurrentRotations.Add(FRotator(0,0,0));
		
		TargetScales.Add(FVector(1,1,1));
		CurrentScales.Add(FVector(1,1,1));
	}

}

