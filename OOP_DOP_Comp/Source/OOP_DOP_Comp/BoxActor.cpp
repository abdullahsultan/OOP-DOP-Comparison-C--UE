// Fill out your copyright notice in the Description page of Project Settings.


#include "BoxActor.h"

// Sets default values
ABoxActor::ABoxActor()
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
	BoxStaticMeshComponent->AddToRoot();
}

// Called when the game starts or when spawned
void ABoxActor::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ABoxActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ABoxActor::SetMoveSpeed(const int32 InMoveSpeed)
{
	MoveSpeed = InMoveSpeed;
}

bool ABoxActor::DoesNeedTargetUpdate() const
{
	float dist = FVector::Dist(GetActorLocation(), TargetLocation);
	UE_LOG(LogTemp, Warning, TEXT("New Random Target Location: %f"), dist);
	return dist > DistanceThreshold;
}

void ABoxActor::SetNewRandomTarget(const FVector NewLocation)
{
	TargetLocation = NewLocation;
}

void ABoxActor::MoveTowardsTarget(float DeltaTime)
{
	FVector CurrentLocation = GetActorLocation();
	FVector Direction = TargetLocation - CurrentLocation;
	Direction.Normalize();
	FVector NewLocation = CurrentLocation + Direction * MoveSpeed * DeltaTime;
	SetActorLocation(NewLocation);
}

