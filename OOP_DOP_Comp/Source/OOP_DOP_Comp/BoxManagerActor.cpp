// Fill out your copyright notice in the Description page of Project Settings.


#include "BoxManagerActor.h"

#include "BoxActor.h"

// Sets default values
ABoxManagerActor::ABoxManagerActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void ABoxManagerActor::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ABoxManagerActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	for(const auto Box : BoxActorsArray)
	{
		if (Box->DoesNeedTargetUpdate())
		{
			FVector NewLocation = GetRandomLocationInRadius(10000.0f);
			Box->SetNewRandomTarget(NewLocation);
		}
		Box->MoveTowardsTarget(DeltaTime);
	}
}

FVector ABoxManagerActor::GetRandomLocationInRadius(const float Radius)
{
	return FMath::VRand() * (Radius * FMath::Pow(FMath::FRand(), 1.0f / 3.0f));
}

void ABoxManagerActor::SpawnBoxes(const int32 NumberOfBoxes,const int32 Speed)
{
	for (int i = 0; i < NumberOfBoxes; i++)
	{
		BoxActorsArray.Add(GetWorld()->SpawnActor<ABoxActor>(ABoxActor::StaticClass()));
		BoxActorsArray.Last()->SetMoveSpeed(Speed);
	}
}
