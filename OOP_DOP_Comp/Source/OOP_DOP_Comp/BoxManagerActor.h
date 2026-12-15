// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BoxManagerActor.generated.h"

UCLASS()
class OOP_DOP_COMP_API ABoxManagerActor : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ABoxManagerActor();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
private:
	UPROPERTY()
	TArray<class ABoxActor*> BoxActorsArray;
	
	FVector GetRandomLocationInRadius(const float Radius);
	
public:
	
	void SpawnBoxes(const int32 NumberOfBoxes,const int32 Speed);

};
