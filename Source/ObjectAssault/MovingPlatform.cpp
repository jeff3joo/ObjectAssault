// Fill out your copyright notice in the Description page of Project Settings.


#include "MovingPlatform.h"

// Sets default values
AMovingPlatform::AMovingPlatform()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

void MyTestFunction(float num1, int num2, FString str1)
{
	UE_LOG(LogTemp, Display, TEXT("MyTestFunction called"));
	UE_LOG(LogTemp, Display, TEXT("Float Para, ::: %f"),num1);
	UE_LOG(LogTemp, Display, TEXT("Int Para, ::::: %d"),num2);
	UE_LOG(LogTemp, Display, TEXT("String Para, :: %s"),*str1);
}

// Called when the game starts or when spawned
void AMovingPlatform::BeginPlay()
{
	Super::BeginPlay();
	StartLocation = GetActorLocation();
	FString MyName = GetName();
	MyTestFunction(12.0f,69,MyName);
}

// Called every frame
void AMovingPlatform::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	MovePlatform(DeltaTime);
	RotatePlatform(DeltaTime);
}

//This Moves Platform
void AMovingPlatform::MovePlatform(float DeltaTime)
{
	FVector CurrentLocation = GetActorLocation();
	CurrentLocation += (PlatformVelocity * DeltaTime);

	SetActorLocation(CurrentLocation);

	DistanceMoved = FVector::Dist(StartLocation, CurrentLocation);

	if (DistanceMoved > MoveDistance) {

		FVector MoveDirection = PlatformVelocity.GetSafeNormal();
		FVector NewStartLocation = StartLocation + (MoveDirection * MoveDistance);
		StartLocation = NewStartLocation;
		PlatformVelocity = -PlatformVelocity;
	}
}

//This Rotates Platform
void AMovingPlatform::RotatePlatform(float DeltaTime)
{
	FRotator RotationToAdd = RotationVelocity * DeltaTime;
	AddActorLocalRotation(RotationToAdd);
}
