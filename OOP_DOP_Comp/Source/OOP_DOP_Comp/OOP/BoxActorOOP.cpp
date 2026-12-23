// Fill out your copyright notice in the Description page of Project Settings.


#include "BoxActorOOP.h"

// Sets default values
ABoxActorOOP::ABoxActorOOP()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	BoxStaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BoxMeshComponent"));
	
	const ConstructorHelpers::FObjectFinder<UStaticMesh> BoxCubeMesh (TEXT("/Engine/BasicShapes/Cube"));
	if (BoxCubeMesh.Succeeded())
	{
		BoxCubeMesh.Object->SetCustomizedCollision(false);
		BoxStaticMeshComponent->SetStaticMesh(BoxCubeMesh.Object);
		BoxStaticMeshComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	}
}

// Called when the game starts or when spawned
void ABoxActorOOP::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ABoxActorOOP::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (DoesNeedLocationTargetUpdate())
	{
		FVector NewLocation = GetRandomLocationInRadius(10000.0f);
		SetNewLocationTarget(NewLocation);
	}
	if (DoesNeedRotationTargetUpdate())
	{
		FRotator NewRotation = GenerateRandomRotation();
		SetNewRotationTarget(NewRotation);
	}
	if (DoesNeedScaleTargetUpdate())
	{
		FVector NewScale = GetRandomScale();
		SetNewScaleTarget(NewScale);
	}
	MoveTowardsTarget(DeltaTime);
	RotateTowardsTarget(DeltaTime);
	ScaleTowardsTarget(DeltaTime);

}

FVector ABoxActorOOP::GetRandomLocationInRadius(const float Radius)
{
	return FMath::VRand() * (Radius * FMath::Pow(FMath::FRand(), 1.0f / 3.0f));
}

FRotator ABoxActorOOP::GenerateRandomRotation()
{
	return FRotator(
		FMath::FRandRange(-180.0f, 180.0f), // Pitch
		FMath::FRandRange(-180.0f, 180.0f), // Yaw
		FMath::FRandRange(-180.0f, 180.0f)  // Roll
	);
}

FVector ABoxActorOOP::GetRandomScale()
{
	return FVector(
		FMath::FRandRange(0.5f, 2.0f), // X
		FMath::FRandRange(0.5f, 2.0f), // Y
		FMath::FRandRange(0.5f, 2.0f)  // Z
	);
}

void ABoxActorOOP::SetMoveSpeed(const float InMoveSpeed)
{
	MoveSpeed = InMoveSpeed;
}

void ABoxActorOOP::SetRotationSpeed(const float InRotationSpeed)
{
	RotationSpeed = InRotationSpeed;
}

void ABoxActorOOP::SetScaleSpeed(const float InScaleSpeed)
{
	ScaleSpeed = InScaleSpeed;
}

bool ABoxActorOOP::DoesNeedLocationTargetUpdate() const
{
	float dist = FVector::Dist(GetActorLocation(), TargetLocation);
	return dist < DistanceThreshold;
}

bool ABoxActorOOP::DoesNeedRotationTargetUpdate() const
{
	float dist = GetActorRotation().GetManhattanDistance(TargetRotation);
	return dist < RotationThreshold;
}

bool ABoxActorOOP::DoesNeedScaleTargetUpdate() const
{
	float dist = FVector::Dist(GetActorScale(), TargetScale);
	return dist < ScaleThreshold;
}

void ABoxActorOOP::SetNewLocationTarget(const FVector NewLocation)
{
	TargetLocation = NewLocation;
}

void ABoxActorOOP::SetNewRotationTarget(const FRotator NewRotation)
{
	TargetRotation = NewRotation;
}

void ABoxActorOOP::SetNewScaleTarget(const FVector NewScale)
{
	TargetScale = NewScale;
}

void ABoxActorOOP::MoveTowardsTarget(float DeltaTime)
{
	FVector NewLocation = FMath::VInterpTo(GetActorLocation(), TargetLocation, DeltaTime, MoveSpeed);//CurrentLocation + Direction * MoveSpeed * DeltaTime;
	SetActorLocation(NewLocation);
}

void ABoxActorOOP::RotateTowardsTarget(float DeltaTime)
{
	FRotator NewRotation = FMath::RInterpConstantTo(GetActorRotation(), TargetRotation, DeltaTime, RotationSpeed);//CurrentLocation + Direction * MoveSpeed * DeltaTime;
	SetActorRotation(NewRotation);
}

void ABoxActorOOP::ScaleTowardsTarget(float DeltaTime)
{
	FVector NewScale = FMath::VInterpConstantTo(GetActorScale(), TargetScale, DeltaTime, ScaleSpeed);
	SetActorScale3D(NewScale);
}

