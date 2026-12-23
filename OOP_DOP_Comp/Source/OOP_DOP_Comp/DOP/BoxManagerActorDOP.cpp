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
		if (DoesNeedLocationTargetUpdate(CurrentLocations[i], TargetLocations[i]))
		{
			FVector NewLocation = GetRandomLocationInRadius(10000.0f);
			MoveTowardsTarget(i, DeltaTime, NewLocation, TargetLocations[i]);
			CurrentLocations[i] = NewLocation;
		}
		if (DoesNeedRotationTargetUpdate(CurrentRotations[i], TargetRotations[i]))
		{
			FRotator NewRotation = GenerateRandomRotation();
			RotateTowardsTarget(i, DeltaTime, NewRotation, TargetRotations[i]);
			CurrentRotations[i] = NewRotation;
		}
		if (DoesNeedScaleTargetUpdate(CurrentScales[i], TargetScales[i]))
		{
			FVector NewScale = GetRandomScale();
			ScaleTowardsTarget(i, DeltaTime, NewScale, TargetScales[i]);
			CurrentScales[i] = NewScale;
		}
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

bool ABoxManagerActorDOP::DoesNeedLocationTargetUpdate(FVector& InCurrentLocation, FVector& InTargetLocation) const
{
	float dist = FVector::Dist(InCurrentLocation, InTargetLocation);
	UE_LOG(LogTemp, Warning, TEXT("Distance from target: %f, Actor Location: %s, Target Location: %s"), dist, *InCurrentLocation.ToString(), *InTargetLocation.ToString());
	return dist < DistanceThreshold;
}

bool ABoxManagerActorDOP::DoesNeedRotationTargetUpdate(FRotator& InCurrentRotation, FRotator& InTargetRotation) const
{
	float dist = InCurrentRotation.GetManhattanDistance(InTargetRotation);
	UE_LOG(LogTemp, Warning, TEXT("Distance from target rotation: %f, Actor Rotation: %s, Target Rotation: %s"), dist, *InCurrentRotation.ToString(), *InTargetRotation.ToString());
	return dist < RotationThreshold;
}

bool ABoxManagerActorDOP::DoesNeedScaleTargetUpdate(FVector& InCurrentTargetScale, FVector& InTargetScale) const
{
	float dist = FVector::Dist(InCurrentTargetScale, InTargetScale);
	UE_LOG(LogTemp, Warning, TEXT("Distance from target scale: %f, Actor Scale: %s, Target Scale: %s"), dist, *InCurrentTargetScale.ToString(), *InTargetScale.ToString());
	return dist < ScaleThreshold;
}

void ABoxManagerActorDOP::MoveTowardsTarget(int32 Index, float DeltaTime, FVector& InCurrentLocation, FVector& InTargetLocation)
{
	FVector NewLocation = FMath::VInterpTo(InCurrentLocation, InTargetLocation, DeltaTime, MoveSpeed);//CurrentLocation + Direction * MoveSpeed * DeltaTime;
	BoxISM->SetRelativeLocation(NewLocation);
}

void ABoxManagerActorDOP::RotateTowardsTarget(int32 Index, float DeltaTime, FRotator& InCurrentRotation, FRotator& InTargetRotation)
{
	FRotator NewRotation = FMath::RInterpConstantTo(InCurrentRotation, InTargetRotation, DeltaTime, RotationSpeed);//CurrentLocation + Direction * MoveSpeed * DeltaTime;
	BoxISM->SetRelativeRotation(NewRotation);
}

void ABoxManagerActorDOP::ScaleTowardsTarget(int32 Index, float DeltaTime, FVector& InCurrentTargetScale, FVector& InTargetScale)
{
	FVector NewScale = FMath::VInterpConstantTo(InCurrentTargetScale, InTargetScale, DeltaTime, ScaleSpeed);
	BoxISM->SetRelativeScale3D(NewScale);
	SetActorScale3D(NewScale);
}

void ABoxManagerActorDOP::SpawnBoxes(const int32 NumberOfBoxes, const float InMovementSpeed, const float InRotationSpeed,
                                     const float InScaleSpeed)
{
	TargetLocations.Reserve(NumberOfBoxes);
	TargetRotations.Reserve(NumberOfBoxes);
	TargetScales.Reserve(NumberOfBoxes);
	
	CurrentLocations.Reserve(NumberOfBoxes);
	CurrentRotations.Reserve(NumberOfBoxes);
	CurrentScales.Reserve(NumberOfBoxes);
	
	MoveSpeed = InMovementSpeed;
	RotationSpeed = InRotationSpeed;
	ScaleSpeed = InScaleSpeed;
	
	for (int32 i = 0; i < NumberOfBoxes; i++)
	{
		BoxISM->AddInstance(FTransform());
		
		TargetLocations.Add(FVector());
		CurrentLocations.Add(FVector());
		
		TargetRotations.Add(FRotator());
		CurrentScales.Add(FVector());
		
		TargetScales.Add(FVector());
		CurrentRotations.Add(FRotator());
	}

}

