// Fill out your copyright notice in the Description page of Project Settings.


#include "TakaraActoro3.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "alaterCharacter.h"

// Sets default values
ATakaraActoro3::ATakaraActoro3()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

    // お宝の当たり判定
    Sphere = CreateDefaultSubobject<USphereComponent>(TEXT("Sphere"));
    RootComponent = Sphere;

    // 当たり判定の大きさ
    Sphere->SetSphereRadius(100.0f);

    Sphere->SetCollisionProfileName(TEXT("Trigger"));
    Sphere->SetGenerateOverlapEvents(true);

    // お宝の見た目
    Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
    Mesh->SetupAttachment(RootComponent);

    // Meshの当たり判定を無効にする
    Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

// Called when the game starts or when spawned
void ATakaraActoro3::BeginPlay()
{
    Super::BeginPlay();
}

// Called every frame
void ATakaraActoro3::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

// お宝3を取得したときの処理
void ATakaraActoro3::NotifyActorBeginOverlap(AActor* OtherActor)
{
	Super::NotifyActorBeginOverlap(OtherActor);

	// プレイヤーか確認
	AalaterCharacter* Player =
		Cast<AalaterCharacter>(OtherActor);

	if (Player)
	{
		// スピードアップのお宝を取得
		Player->bHasSpeedTakara = true;

		// お宝取得メッセージ
		GEngine->AddOnScreenDebugMessage(
			-1,
			5.f,
			FColor::Green,
			TEXT("Speed Takara GET!!")
		);

		// お宝を消す
		Destroy();
	}
}