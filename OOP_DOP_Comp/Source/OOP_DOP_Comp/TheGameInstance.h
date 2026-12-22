// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "TheGameInstance.generated.h"

class ABoxActor;
/**
 * 
 */
UCLASS()
class OOP_DOP_COMP_API UTheGameInstance : public UGameInstance
{
	GENERATED_BODY()
private:
	UPROPERTY()
	class ABoxManagerActorOOP* ManagerActor;
	
	void SpawnManagerActor();
public:
	virtual void Init() override;
	
	UFUNCTION(BlueprintCallable)
	void SpawnBoxes(const int32 NumberOfBoxes,const float MovementSpeed, const float RotationSpeed, const float ScaleSpeed) const; 
};
