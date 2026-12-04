// Fill out your copyright notice in the Description page of Project Settings.


#include "ThePlayer.h"

// Sets default values
AThePlayer::AThePlayer()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void AThePlayer::BeginPlay()
{
	Super::BeginPlay();
}

// Called every frame
void AThePlayer::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void AThePlayer::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	UEnhancedInputComponent* Input = Cast<UEnhancedInputComponent>(PlayerInputComponent);

	Input->BindAction(AimingInputAction, ETriggerEvent::Triggered, this, &AThePlayer::Teste);
}

void AThePlayer::Teste()
{
	GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Red, TEXT("qwerty"));
}

void AThePlayer::DoMyDamate(int damage)
{
	this->hp -= damage;
}

void AThePlayer::InitializeStart(ACPP_TrainManagerActor* _trainManager)
{
	if (!_trainManager)
	{
		GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Red, TEXT("train manager reference on the player start initialize in null"));
		return;
	}

	trainManager = _trainManager;

	//trainManager->CreateTrain();

	GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Red, TEXT("azertyu"));
}

void AThePlayer::CreateNewTrain(FVector spawnPosition, int wagonsCount)
{
	trainManager->CreateTrain(spawnPosition, wagonsCount);
}