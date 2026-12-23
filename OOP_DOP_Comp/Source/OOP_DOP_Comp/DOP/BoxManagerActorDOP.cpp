// Fill out your copyright notice in the Description page of Project Settings.


#include "BoxManagerActorDOP.h"

#include "Components/InstancedStaticMeshComponent.h"

// Sets default values
ABoxManagerActorDOP::ABoxManagerActorDOP()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	BoxISM = CreateDefaultSubobject<UInstancedStaticMeshComponent>(TEXT("BoxISM"));
	
	const ConstructorHelpers::FObjectFinder<UStaticMesh> BoxCubeMesh (TEXT("/Engine/BasicShapes/Cube"));
	if (BoxCubeMesh.Succeeded())
	{
		BoxCubeMesh.Object->SetCustomizedCollision(false);
		BoxISM->SetStaticMesh(BoxCubeMesh.Object);
		BoxISM->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	}
}

// Called when the game starts or when spawned
void ABoxManagerActorDOP::BeginPlay()
{
	Super::BeginPlay();
}

void ABoxManagerActorDOP::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	BoxISM->DestroyComponent();
	Super::EndPlay(EndPlayReason);
}

// Called every frame
void ABoxManagerActorDOP::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	for (int i = 0; i < BoxISM->GetNumInstances(); i++)
	{
		if (DoesNeedLocationTargetUpdate(i))
		{
			TargetLocations[i] = GetRandomLocationInRadius(10000.0f);
		}
		MoveTowardsTarget(i, DeltaTime);
		if (DoesNeedRotationTargetUpdate(i))
		{
			TargetRotations[i] = GenerateRandomRotation();
		}
		RotateTowardsTarget(i, DeltaTime);
		if (DoesNeedScaleTargetUpdate(i))
		{
			TargetScales[i] = GetRandomScale();
		}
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
	UE_LOG(LogTemp, Warning, TEXT("Distance from target: %f, Actor Location: %s, Target Location: %s"), dist, *CurrentLocations[Index].ToString(), *TargetLocations[Index].ToString());
	return dist < DistanceThreshold;
}

bool ABoxManagerActorDOP::DoesNeedRotationTargetUpdate(int32 Index) const
{
	float dist = CurrentRotations[Index].GetManhattanDistance(TargetRotations[Index]);
	UE_LOG(LogTemp, Warning, TEXT("Distance from target rotation: %f, Actor Rotation: %s, Target Rotation: %s"), dist, *CurrentRotations[Index].ToString(), *TargetRotations[Index].ToString());
	return dist < RotationThreshold;
}

bool ABoxManagerActorDOP::DoesNeedScaleTargetUpdate(int32 Index) const
{
	float dist = FVector::Dist(CurrentScales[Index], TargetScales[Index]);
	UE_LOG(LogTemp, Warning, TEXT("Distance from target scale: %f, Actor Scale: %s, Target Scale: %s"), dist, *CurrentScales[Index].ToString(), *TargetScales[Index].ToString());
	return dist < ScaleThreshold;
}

void ABoxManagerActorDOP::MoveTowardsTarget(int32 Index, float DeltaTime)
{
	CurrentLocations[Index] = FMath::VInterpTo(CurrentLocations[Index],	TargetLocations[Index],	DeltaTime,	MoveSpeed);
	BoxISM->UpdateInstanceTransform(Index, FTransform(CurrentRotations[Index], CurrentLocations[Index], CurrentScales[Index]), true, false, true);
}

void ABoxManagerActorDOP::RotateTowardsTarget(int32 Index, float DeltaTime)
{
	CurrentRotations[Index] = FMath::RInterpConstantTo(CurrentRotations[Index],	TargetRotations[Index],	DeltaTime, RotationSpeed);
	BoxISM->UpdateInstanceTransform(Index, FTransform(CurrentRotations[Index], CurrentLocations[Index], CurrentScales[Index]), true, false, true);
}

void ABoxManagerActorDOP::ScaleTowardsTarget(int32 Index, float DeltaTime)
{
	CurrentScales[Index] = FMath::VInterpConstantTo(CurrentScales[Index], TargetScales[Index], DeltaTime, ScaleSpeed);
	BoxISM->UpdateInstanceTransform(Index, FTransform(CurrentRotations[Index], CurrentLocations[Index], CurrentScales[Index]), true, false, true);
}

void ABoxManagerActorDOP::SpawnBoxes(const int32 NumberOfBoxes, const float InMovementSpeed, const float InRotationSpeed, const float InScaleSpeed)
{
	
	MoveSpeed = InMovementSpeed;
	RotationSpeed = InRotationSpeed;
	ScaleSpeed = InScaleSpeed;
	
	for (int32 i = 0; i < NumberOfBoxes; i++)
	{
		BoxISM->AddInstance(FTransform(FRotator(0, 0, 0), FVector(0,0,0), FVector(1,1,1)));
		
		TargetLocations.Add(FVector(0,0,0));
		CurrentLocations.Add(FVector());
		
		TargetRotations.Add(FRotator(0,0,0));
		CurrentRotations.Add(FRotator(0,0,0));
		
		TargetScales.Add(FVector(1,1,1));
		CurrentScales.Add(FVector(1,1,1));
	}

}

