// Fill out your copyright notice in the Description page of Project Settings.


#include "TheGameInstance.h"

#include "DOP/BoxManagerActorDOP.h"
#include "OOP/BoxManagerActorOOP.h"

void UTheGameInstance::Init()
{
	Super::Init();
}

void UTheGameInstance::Shutdown()
{
	if (IsValid(OOPManagerActor))
	{
		OOPManagerActor->Destroy();
		OOPManagerActor = nullptr;
	}
	if (IsValid(DOPManagerActor))
	{
		DOPManagerActor->Destroy();
		DOPManagerActor = nullptr;
	}
	Super::Shutdown();
}

void UTheGameInstance::SpawnOOPManagerActor(const int32 NumberOfBoxes,const float MovementSpeed, const float RotationSpeed, const float ScaleSpeed)
{
	if (IsValid(OOPManagerActor))
	{
		OOPManagerActor->Destroy();
		OOPManagerActor = nullptr;
	}
	if (IsValid(DOPManagerActor))
	{
		DOPManagerActor->Destroy();
		DOPManagerActor = nullptr;
	}
	OOPManagerActor = GetWorld()->SpawnActor<ABoxManagerActorOOP>(ABoxManagerActorOOP::StaticClass());
	OOPManagerActor->SpawnBoxes(NumberOfBoxes, MovementSpeed, RotationSpeed, ScaleSpeed);
}

void UTheGameInstance::SpawnDOPManagerActor(const int32 NumberOfBoxes,const float MovementSpeed, const float RotationSpeed, const float ScaleSpeed)
{
	if (IsValid(OOPManagerActor))
	{
		OOPManagerActor->Destroy();
		OOPManagerActor = nullptr;
	}
	if (IsValid(DOPManagerActor))
	{
		DOPManagerActor->Destroy();
		DOPManagerActor = nullptr;
	}
	DOPManagerActor = GetWorld()->SpawnActor<ABoxManagerActorDOP>(ABoxManagerActorDOP::StaticClass());
	DOPManagerActor->SpawnBoxes(NumberOfBoxes, MovementSpeed, RotationSpeed, ScaleSpeed);
}

