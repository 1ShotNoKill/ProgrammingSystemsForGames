// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AnimalBase.h"
#include <Components/FiniteStateMachine/Ai_StateMachine.h>
#include "Animal_Rabbit.generated.h"


/**
 * 
 */
UCLASS()
class PSFG_ARTEFACT_API AAnimal_Rabbit : public AAnimalBase
{
	GENERATED_BODY()
public:
	AAnimal_Rabbit();
	~AAnimal_Rabbit();

	/*Getters*/
	UAi_StateMachine* GetStateMachine();
	UAnimalMovementComponent* GetMovementComp();

protected:
	UPROPERTY(VisibleAnywhere)
	UAi_StateMachine* AIComponent;
	virtual void BeginPlay() override;


};
