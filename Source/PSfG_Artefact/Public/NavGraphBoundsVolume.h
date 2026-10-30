// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include <Components/BoxComponent.h>
#include "NavGraph.h"
#include "NavGraphBoundsVolume.generated.h"


UCLASS()
class PSFG_ARTEFACT_API ANavGraphBoundsVolume : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ANavGraphBoundsVolume();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	UBoxComponent* BoundingBox; //This box component is used to set boundaries for the graph size

	NavGraph* CoarseGraph; //This contains the nodes for a coarse graph
	NavGraph* GraphAlongPath; // This contains the nodes for a detailed graph along a path

	UPROPERTY(EditAnywhere, Category = "Debug")
	bool ShowPath = false;
	UPROPERTY(EditAnywhere, Category = "Debug")
	bool Shownodes = false;
	UPROPERTY(EditAnywhere, Category = "Debug")
	int StartNode;
	UPROPERTY(EditAnywhere, Category = "Debug")
	int EndNode;



	void GenerateGraph(NavGraph& Graph);
	bool TraceToGround(FVector Start, FVector End, FVector& OutLocation);

	UPROPERTY(EditAnywhere, Category = "TraceCollision")
	TEnumAsByte<ECollisionChannel> TraceChannel = ECC_Visibility;

	FVector TraceLength; //Defines how long a trace should be regarding Divisions
	UPROPERTY(EditAnywhere);
	int TraceDivisions = 10; //How many times to divide the bounding box into

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
