// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/FiniteStateMachine/States/AbstractState.h"


class PSFG_ARTEFACT_API State_Idle : public AbstractState
{
private:
	FTimerHandle TimerHandle;
	bool Exit = false;
	void EndIdle();
public:
	void OnStateEnter(AAnimal_Rabbit* inanimal) override;

	void OnStateTick(float deltatime) override;

	void OnStateExit() override;
};
