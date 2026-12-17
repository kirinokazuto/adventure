// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "WarpPoint.generated.h"

class USphereComponent;
class ACharacter;

UCLASS()
class ALTEREMOTIONS_API AWarpPoint : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AWarpPoint();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// ワープ判定範囲
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	USphereComponent* WarpRange;

	// ワープ先の座標
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Warp")
	FVector WarpLocation = FVector(0, 0, 100);

	// ワープするための関数
	UFUNCTION(BlueprintCallable)
	void WarpPlayer(ACharacter* Player);
};
