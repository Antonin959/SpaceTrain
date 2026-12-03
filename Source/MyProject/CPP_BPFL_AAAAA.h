// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "CPP_BPFL_AAAAA.generated.h"

/**
 * 
 */
UCLASS()
class MYPROJECT_API UCPP_BPFL_AAAAA : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()
	
public:

	UFUNCTION(BlueprintCallable)
	static int TakeDamate(int hp, int damage);

	UFUNCTION(BlueprintCallable, meta = (ReturnDisplayName = "hp after taken heal"))
	static int TakeHeal(int hp, int heal);
};
