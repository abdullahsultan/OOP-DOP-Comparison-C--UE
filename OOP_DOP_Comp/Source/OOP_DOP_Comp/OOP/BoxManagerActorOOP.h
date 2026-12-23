// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BoxManagerActorOOP.generated.h"

UCLASS()
class OOP_DOP_COMP_API ABoxManagerActorOOP : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ABoxManagerActorOOP();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
private:
	UPROPERTY()
	TArray<class ABoxActorOOP*> BoxActorsArray;
	
	FVector GetRandomLocationInRadius(const float Radius);
	FRotator GenerateRandomRotation();
	FVector GetRandomScale();
	
public:
	
	void SpawnBoxes(const int32 NumberOfBoxes,const float MovementSpeed, const float RotationSpeed, const float ScaleSpeed);

};
