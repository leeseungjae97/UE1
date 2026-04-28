// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MyActor.generated.h"

UCLASS()
class UE1_API AMyActor : public AActor
{
	GENERATED_BODY()
	
private:
	float Speed;
	float TurnSpeed;
	
	float RandomMoveDistance;
	float RandomTurnDegree;
	
	bool bCompleteMove;
	bool bReportPrinted;
	float bt;
	
	int IntervalCount;
	float LogInterval;
	float LogElapsedTime;
	
	float MovedDistance;
	int EventTriggeredCount;
	
	FVector RandomLocation;
	FRotator RandomRotation;
public:	
	// Sets default values for this actor's properties
	AMyActor();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	void Move(float DeltaTime);
	bool Turn(float DeltaTime);
	
	void RandomFunc();
	
	void TriggerEvent();
};
