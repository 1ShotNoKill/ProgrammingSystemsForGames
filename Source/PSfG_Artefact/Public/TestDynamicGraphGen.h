// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "NavGraph.h"
#include "TestDynamicGraphGen.generated.h"


UCLASS()
class PSFG_ARTEFACT_API ATestDynamicGraphGen : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ATestDynamicGraphGen();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	int TraceLength;
	int Length;
	//int Width;

	UPROPERTY(EditAnywhere, Category = "TraceCollision")
	TEnumAsByte<ECollisionChannel> TraceChannel = ECC_Visibility;



};
