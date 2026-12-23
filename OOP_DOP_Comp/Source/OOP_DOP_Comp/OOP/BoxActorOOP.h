// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BoxActorOOP.generated.h"

UCLASS()
class OOP_DOP_COMP_API ABoxActorOOP : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ABoxActorOOP();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
private:
	float MoveSpeed{1.0f};
	float RotationSpeed{ 0.2f };
	float ScaleSpeed{ 0.1f };

	FVector TargetLocation{};
	FRotator TargetRotation{};
	FVector TargetScale{};

	float DistanceThreshold{10};
	float RotationThreshold{10};
	float ScaleThreshold{0.2};

	FVector GetRandomLocationInRadius(const float Radius);
	FRotator GenerateRandomRotation();
	FVector GetRandomScale();

public:
	void SetMoveSpeed(const float InMoveSpeed);
	void SetRotationSpeed(const float InRotationSpeed);
	void SetScaleSpeed(const float InScaleSpeed);

	bool DoesNeedLocationTargetUpdate() const;
	bool DoesNeedRotationTargetUpdate() const;
	bool DoesNeedScaleTargetUpdate() const;

	void SetNewLocationTarget(const FVector NewLocation);
	void SetNewRotationTarget(const FRotator NewRotation);
	void SetNewScaleTarget(const FVector NewScale);

	void MoveTowardsTarget(float DeltaTime);
	void RotateTowardsTarget(float DeltaTime);
	void ScaleTowardsTarget(float DeltaTime);

	UPROPERTY(EditAnywhere)
	UStaticMeshComponent* BoxStaticMeshComponent;
};
