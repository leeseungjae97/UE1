// Fill out your copyright notice in the Description page of Project Settings.


#include "MyActor.h"

#include "CopyTextureShaders.h"

// Sets default values
AMyActor::AMyActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	FVector ActorLocation = GetActorLocation();
	
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Red, TEXT("Hello Unreal5"));
		GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Blue, FString::Printf(TEXT("Actor : %s"), *GetName()));
		GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Blue, FString::Printf(TEXT("Actor : %s"), *ActorLocation.ToString()));
		
	}
	
	SetActorLocation(FVector(0,50,0));
	IntervalCount = 0;
	Speed = 500.f;
	TurnSpeed = 20.f;
	LogInterval = 1.5f;
	LogElapsedTime = 0.f;
	
	MovedDistance = 0.0f;
	EventTriggeredCount = 0;
	bCompleteMove = true;
	bReportPrinted = false;
}

// Called when the game starts or when spawned
void AMyActor::BeginPlay()
{
	Super::BeginPlay();
}

// Called every frame
void AMyActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	if (bCompleteMove)
		RandomFunc();	
	
	if (Turn(DeltaTime))
		Move(DeltaTime);
	
}

void AMyActor::Move(float DeltaTime)
{
	const FVector CurrentLocation = GetActorLocation();

	FVector ToTarget = RandomLocation - CurrentLocation;
	ToTarget.Z = 0.f;

	const float Distance = ToTarget.Size();

	if (Distance <= 0.1f)
	{
		SetActorLocation(RandomLocation);
		bCompleteMove = true;
		return;
	}

	const FVector Direction = ToTarget.GetSafeNormal();

	const float MoveStep = Speed * DeltaTime;

	FVector NewLocation;

	if (MoveStep >= Distance)
	{
		NewLocation = RandomLocation;
		bCompleteMove = true;
	}
	else
	{
		NewLocation = CurrentLocation + Direction * MoveStep;
	}

	SetActorLocation(NewLocation);
	LogElapsedTime += DeltaTime;
	if (LogElapsedTime >= LogInterval)
	{
		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(
				-1,
				3.0f,
				FColor::Blue,
				FString::Printf(TEXT("Actor : %s"), *GetActorLocation().ToString())
			);
		}
		LogElapsedTime = 0.0f;
	}
}

bool AMyActor::Turn(float DeltaTime)
{
	if (GetActorRotation().Equals(RandomRotation, 2.f))
	{
		SetActorRotation(RandomRotation);
		bt = 0;
		return true;
	}
	
	FRotator Current = GetActorRotation();
	bt += DeltaTime;
	FRotator NewRotation = FMath::RInterpTo(
		Current,
		RandomRotation,
		bt / 1,
		TurnSpeed
	);

	SetActorRotation(NewRotation);
	
	return false;
}

void AMyActor::RandomFunc()
{
	if (IntervalCount >= 10)
	{
		if (!bReportPrinted)
		{
			if (GEngine)
			{
				GEngine->AddOnScreenDebugMessage(
					-1,
					10.0f,
					FColor::Blue,
					FString::Printf(TEXT("[Report] : total dist : %f, event triggered count : %d"), MovedDistance, EventTriggeredCount)
				);
			}
			bReportPrinted = true;
		}
		return;
	}

	const FRotator CurrentRotation = GetActorRotation();

	RandomTurnDegree = FMath::FRandRange(-180.f, 180.f);

	FQuat Quat(
		FVector::UpVector,
		FMath::DegreesToRadians(RandomTurnDegree)
	);

	FVector RandomDirection = Quat.RotateVector(GetActorForwardVector()).GetSafeNormal();

	RandomRotation = RandomDirection.Rotation();

	RandomMoveDistance = FMath::FRandRange(100.f, 500.f);
	MovedDistance += RandomMoveDistance;
	RandomLocation = GetActorLocation() + RandomDirection * RandomMoveDistance;

	bCompleteMove = false;
	IntervalCount++;
	
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(
			-1,
			5.0f,
			FColor::Blue,
			FString::Printf(TEXT("%d Actor : dist %f, rot %s"), IntervalCount, RandomMoveDistance, *RandomRotation.ToString())
		);
	}
	
	TriggerEvent();
}

void AMyActor::TriggerEvent()
{
	if (FMath::RandRange(0, 1))
	{
		EventTriggeredCount++;
		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(
				-1,
				5.0f,
				FColor::Blue,
				TEXT("Event Triggered")
			);
		}
	}
}


