// Fill out your copyright notice in the Description page of Project Settings.


#include "State_Idle.h"
#include "Animal_Rabbit.h"


void State_Idle::EndIdle()
{
	Exit = true;
	TimerHandle.Invalidate();
}

void State_Idle::OnStateEnter(AAnimal_Rabbit* inanimal)
{
	AbstractState::OnStateEnter(inanimal);

	float IdleDuration = FMath::RandRange(3.0f, 8.0f);
	UE_LOG(LogTemp, Warning, TEXT("Entered Idle State"));

	FTimerDelegate TimerDelegate;
	TimerDelegate.BindRaw(this, &State_Idle::EndIdle);

	if(Animal)Animal->GetWorldTimerManager().SetTimer(TimerHandle, TimerDelegate, IdleDuration, false);
}

void State_Idle::OnStateTick(float deltatime)
{
	if (Exit)
	{
		Exit = false;
		UAi_StateMachine* StateMachine = Animal->GetStateMachine();
		if (StateMachine)StateMachine->RandomState();
	}
}

void State_Idle::OnStateExit()
{
	Animal = nullptr;
}
