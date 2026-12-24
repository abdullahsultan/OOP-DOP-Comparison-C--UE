// Fill out your copyright notice in the Description page of Project Settings.


#include "BoxActorDOP.h"

// Sets default values
ABoxActorDOP::ABoxActorDOP()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
	
	BoxStaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BoxMeshComponent"));
	
	const ConstructorHelpers::FObjectFinder<UStaticMesh> BoxCubeMesh (TEXT("/Engine/BasicShapes/Cube"));
	if (BoxCubeMesh.Succeeded())
	{
		BoxCubeMesh.Object->SetCustomizedCollision(false);
		BoxStaticMeshComponent->SetStaticMesh(BoxCubeMesh.Object);
		BoxStaticMeshComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	}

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

