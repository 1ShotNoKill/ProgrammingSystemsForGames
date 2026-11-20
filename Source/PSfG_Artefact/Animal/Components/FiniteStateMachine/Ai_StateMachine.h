// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"


//Abstract State
#include "States/AbstractState.h"
//ConcreteStates
#include "States/State_Idle.h"
#include "States/State_Roam.h"



#include "Ai_StateMachine.generated.h"



UENUM(BlueprintType)
enum class EStates : uint8
{
	Idle UMETA(DisplayName = "Idle"),
	Roam UMETA(DisplayName = "Roam"),
	Flee UMETA(DisplayName = "Flee"),
	Graze UMETA(DisplayName = "Graze")
};

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class PSFG_ARTEFACT_API UAi_StateMachine : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UAi_StateMachine();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

	AAnimal_Rabbit* Owner;
	AbstractState* CurrentState;
public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	void ChangeState(EStates newstate);
	void RandomState();
		
};
