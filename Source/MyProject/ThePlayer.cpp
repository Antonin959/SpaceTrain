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

	playerController = Cast<APlayerController>(GetController());

	if (!playerController)
	{
		GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Red, TEXT("playerController not valid"));
		return;
	}

	playerController->bShowMouseCursor = true;
	playerController->SetInputMode(FInputModeGameAndUI());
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

	Input->BindAction(forceSpawnInputAction, ETriggerEvent::Started, this, &AThePlayer::SpawnTrainEvent);
	Input->BindAction(clicInputAction, ETriggerEvent::Started, this, &AThePlayer::ClicEvent);
}

void AThePlayer::SpawnTrainEvent()
{
	GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Red, TEXT("input event started"));

	trainManager->CreateTrain(FVector(0, 0, 0), 3, FVector(0, 0, 10));
}

void AThePlayer::ClicEvent()
{
	FVector worldPosition, worldDirection;
	playerController->DeprojectMousePositionToWorld(worldPosition, worldDirection);

	FHitResult hit;
	bool bHit = GetWorld()->LineTraceSingleByChannel(hit, worldPosition, worldPosition + worldDirection * 10000, ECC_Visibility);

	if (bHit)
	{
		AActor* hitActor = hit.GetActor();

		FVector normal = hit.ImpactNormal;
		FVector hitPosition = hit.ImpactPoint;

		//aaa->SetActorLocation(hitPosition);

		trainManager->CreateTrain(hit.ImpactPoint + hit.ImpactNormal * 100, 3, hit.ImpactNormal * 1000);
	}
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
}