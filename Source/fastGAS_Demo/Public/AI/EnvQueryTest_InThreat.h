// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "EnvironmentQuery/EnvQueryTest.h"
#include "EnvQueryTest_InThreat.generated.h"

/**
 * 
 */
UCLASS()
class FASTGAS_DEMO_API UEnvQueryTest_InThreat : public UEnvQueryTest
{
	GENERATED_BODY()
	
public:
	UEnvQueryTest_InThreat();

	virtual void RunTest(FEnvQueryInstance& QueryInstance) const override;
};
