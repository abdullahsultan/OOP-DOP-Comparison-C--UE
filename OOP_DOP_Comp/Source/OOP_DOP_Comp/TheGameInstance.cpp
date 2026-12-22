// Fill out your copyright notice in the Description page of Project Settings.


#include "TheGameInstance.h"

#include "OOP/BoxManagerActorOOP.h"

void UTheGameInstance::Init()
{
	Super::Init();
	SpawnManagerActor();
}

void UTheGameInstance::SpawnManagerActor()
{
	ManagerActor = GetWorld()->SpawnActor<ABoxManagerActorOOP>(ABoxManagerActorOOP::StaticClass());
}

void UTheGameInstance::SpawnBoxes(const int32 NumberOfBoxes,const float MovementSpeed, const float RotationSpeed, const float ScaleSpeed) const
{
	ManagerActor->SpawnBoxes(NumberOfBoxes, MovementSpeed, RotationSpeed, ScaleSpeed);
}
