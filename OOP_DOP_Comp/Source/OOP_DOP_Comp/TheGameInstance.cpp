// Fill out your copyright notice in the Description page of Project Settings.


#include "TheGameInstance.h"

#include "BoxManagerActor.h"

void UTheGameInstance::Init()
{
	Super::Init();
	SpawnManagerActor();
}

void UTheGameInstance::SpawnManagerActor()
{
	ManagerActor = GetWorld()->SpawnActor<ABoxManagerActor>(ABoxManagerActor::StaticClass());
}

void UTheGameInstance::SpawnBoxes(const int32 NumberOfBoxes,const int32 MovementSpeed) const
{
	ManagerActor->SpawnBoxes(NumberOfBoxes, MovementSpeed);
}
