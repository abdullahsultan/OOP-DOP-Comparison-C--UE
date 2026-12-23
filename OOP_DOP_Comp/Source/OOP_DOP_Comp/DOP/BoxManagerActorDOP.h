// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BoxManagerActorDOP.generated.h"

UCLASS()
class OOP_DOP_COMP_API ABoxManagerActorDOP : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ABoxManagerActorDOP();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
private:
	TArray<FVector> TargetLocations{};
	TArray<FRotator> TargetRotations{};
	TArray<FVector> TargetScales{};
	
	TArray<FVector> CurrentLocations{};
	TArray<FRotator> CurrentRotations{};
	TArray<FVector> CurrentScales{};
	
	float MoveSpeed{1.0f};
	float RotationSpeed{ 0.2f };
	float ScaleSpeed{ 0.1f };
	
	float DistanceThreshold{10};
	float RotationThreshold{4};
	float ScaleThreshold{0.2};
	
	FVector GetRandomLocationInRadius(const float Radius);
	FRotator GenerateRandomRotation();
	FVector GetRandomScale();
	
	UPROPERTY(EditAnywhere)
	UInstancedStaticMeshComponent* BoxISM;

	bool DoesNeedLocationTargetUpdate(int32 Index) const;
	bool DoesNeedRotationTargetUpdate(int32 Index) const;
	bool DoesNeedScaleTargetUpdate(int32 Index) const;
	
	void MoveTowardsTarget(int32 Index, float DeltaTime);
	void RotateTowardsTarget(int32 Index, float DeltaTime);
	void ScaleTowardsTarget(int32 Index, float DeltaTime);
	
public:
	UFUNCTION(BlueprintCallable)
	void SpawnBoxes(const int32 NumberOfBoxes,const float InMovementSpeed, const float InRotationSpeed, const float InScaleSpeed);

};
