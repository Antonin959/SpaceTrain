// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "CPP_TrainManagerActor.h"
#include "EnhancedInputComponent.h"
#include "InputAction.h"
#include "ThePlayer.generated.h"

UCLASS()
class MYPROJECT_API AThePlayer : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AThePlayer();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

private:
	ACPP_TrainManagerActor* trainManager;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int hp;

	UFUNCTION(BlueprintCallable)
	void DoMyDamate(int damage);

	UFUNCTION(BlueprintCallable)
	void InitializeStart(ACPP_TrainManagerActor* _trainManager);

	UFUNCTION(BlueprintCallable)
	void CreateNewTrain(FVector spawnPosition, int wagonsCount);

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	UInputAction* AimingInputAction;

	void Teste();
};
