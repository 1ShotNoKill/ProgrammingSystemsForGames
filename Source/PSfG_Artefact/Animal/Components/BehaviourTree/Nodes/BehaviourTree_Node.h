// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"

UENUM()
enum class EStatus
{
	Running,
	Success,
	Failure
};
template<typename Time, typename Event, typename... Args>
	struct BTNode
	{
		//virtual ~BehaviourTree_Node() = default;
		virtual void OnStart(Args ... args) = 0;
		virtual EStatus OnUpdate(Time, Event, Args... args) = 0;
		virtual void OnEvent(Event event, Args... args) = 0;
		virtual void OnComplete(EStatus, Args... args) = 0;
		virtual void OnAbort(Args... args) = 0;
	};
