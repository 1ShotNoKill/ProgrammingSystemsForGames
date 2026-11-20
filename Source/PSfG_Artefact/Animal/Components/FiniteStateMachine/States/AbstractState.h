// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"

class AAnimal_Rabbit;

class PSFG_ARTEFACT_API AbstractState
{
protected:
	AAnimal_Rabbit* Animal = nullptr;
public:
	virtual ~AbstractState() = default;

	virtual void OnStateEnter(AAnimal_Rabbit* inanimal)
	{
		Animal = inanimal;
	}

	virtual void OnStateTick(float deltatime) = 0;

	virtual void OnStateExit() = 0;
};
