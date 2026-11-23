// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "NavGraphBoundsVolume.h"
#include <queue>
#include "AnimalMovementComponent.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class PSFG_ARTEFACT_API UAnimalMovementComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UAnimalMovementComponent();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

	ANavGraphBoundsVolume* GetNavGraph();
	std::queue<FVector> WayPoints;
	TOptional<FVector> CurrentWayPoint;
	FVector DirToWayPoint;
	float AcceptableRadius = 100.f;
	TOptional<FVector> TargetLocation;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	bool MoveToDesired(FVector end);
	void MoveToRandom();
	FVector GetRandomVectorInRange(FVector location, float range);
	float MovementSpeed = 300.f;
	bool bIsMoving = false;
	FTimerHandle TimerHandle;
	/*Getters*/
public:
	bool HasWaypoints();
	bool CurrentWayPointSet();
	bool HasReachedDestination();
};
