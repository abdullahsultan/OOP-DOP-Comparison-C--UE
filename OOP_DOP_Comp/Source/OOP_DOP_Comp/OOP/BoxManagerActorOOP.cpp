// Fill out your copyright notice in the Description page of Project Settings.


#include "BoxManagerActorOOP.h"

#include "BoxActorOOP.h"

// Sets default values
ABoxManagerActorOOP::ABoxManagerActorOOP()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

}

// Called when the game starts or when spawned
void ABoxManagerActorOOP::BeginPlay()
{
	Super::BeginPlay();
	
}

void ABoxManagerActorOOP::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
}

// Called every frame
void ABoxManagerActorOOP::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
}

void ABoxManagerActorOOP::SpawnBoxes(const int32 NumberOfBoxes,const float MovementSpeed, const float RotationSpeed, const float ScaleSpeed)
{
	for (int i = 0; i < NumberOfBoxes; i++)
	{
		ABoxActorOOP* NewBox = GetWorld()->SpawnActor<ABoxActorOOP>(ABoxActorOOP::StaticClass());
		NewBox->SetMoveSpeed(MovementSpeed);
		NewBox->SetRotationSpeed(RotationSpeed);
		NewBox->SetScaleSpeed(ScaleSpeed);
	}
}
