// Fill out your copyright notice in the Description page of Project Settings.


#include "BoxActorOOP.h"

// Sets default values
ABoxActorOOP::ABoxActorOOP()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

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
	UE_LOG(LogTemp, Warning, TEXT("Distance from target: %f, Actor Location: %s, Target Location: %s"), dist, *GetActorLocation().ToString(), *TargetLocation.ToString());
	return dist < DistanceThreshold;
}

bool ABoxActorOOP::DoesNeedRotationTargetUpdate() const
{
	float dist = GetActorRotation().GetManhattanDistance(TargetRotation);
	UE_LOG(LogTemp, Warning, TEXT("Distance from target rotation: %f, Actor Rotation: %s, Target Rotation: %s"), dist, *GetActorRotation().ToString(), *TargetRotation.ToString());
	return dist < RotationThreshold;
}

bool ABoxActorOOP::DoesNeedScaleTargetUpdate() const
{
	float dist = FVector::Dist(GetActorScale(), TargetScale);
	UE_LOG(LogTemp, Warning, TEXT("Distance from target scale: %f, Actor Scale: %s, Target Scale: %s"), dist, *GetActorScale().ToString(), *TargetScale.ToString());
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

