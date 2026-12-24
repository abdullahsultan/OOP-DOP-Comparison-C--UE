// Fill out your copyright notice in the Description page of Project Settings.


#include "BoxActorDOP.h"

// Sets default values
ABoxActorDOP::ABoxActorDOP()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
}

// Called when the game starts or when spawned
void ABoxActorDOP::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ABoxActorDOP::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

