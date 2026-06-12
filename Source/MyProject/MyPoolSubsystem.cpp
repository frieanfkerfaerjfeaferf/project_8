#include "MyPoolSubsystem.h"
#include "PooledBullet.h"
#include "Engine/World.h"

void UMyPoolSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
    Super::Initialize(Collection);
    UE_LOG(LogTemp, Warning, TEXT("MyPoolSubsystem 시작됨!"));
}

void UMyPoolSubsystem::Deinitialize()
{
    Super::Deinitialize();
    BulletPool.Empty();
    UE_LOG(LogTemp, Warning, TEXT("MyPoolSubsystem 종료됨!"));
}

void UMyPoolSubsystem::InitPool(TSubclassOf<APooledBullet> BulletClass, int32 Count)
{
    UWorld* World = GetGameInstance()->GetWorld();

    if (!World)
    {
        UE_LOG(LogTemp, Error, TEXT("InitPool : World를 찾을 수 없어요!"));
        return;
    }

    if (!BulletClass)
    {
        UE_LOG(LogTemp, Error, TEXT("InitPool : BulletClass가 없어요!"));
        return;
    }

    for (int32 i = 0; i < Count; i++)
    {
        FActorSpawnParameters SpawnParams;
        SpawnParams.SpawnCollisionHandlingOverride =
            ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

        APooledBullet* NewBullet = World->SpawnActor<APooledBullet>(
            BulletClass,
            FVector(0.f, 0.f, -10000.f),
            FRotator::ZeroRotator,
            SpawnParams
        );

        if (NewBullet)
        {
            BulletPool.Add(NewBullet);
        }
    }

    UE_LOG(LogTemp, Warning, TEXT("풀 초기화 완료! 총알 %d개 생성됨"), BulletPool.Num());
}

APooledBullet* UMyPoolSubsystem::GetBulletFromPool(FVector Location, FRotator Rotation)
{
    for (APooledBullet* Bullet : BulletPool)
    {
        if (Bullet && !Bullet->bIsActive)
        {
            Bullet->ActivateBullet(Location, Rotation);
            return Bullet;
        }
    }

    UE_LOG(LogTemp, Warning, TEXT("풀에 남은 총알이 없어요!"));
    return nullptr;
}

void UMyPoolSubsystem::ReturnBulletToPool(APooledBullet* Bullet)
{
    if (!Bullet) return;

    Bullet->DeactivateBullet();
    UE_LOG(LogTemp, Warning, TEXT("총알이 풀로 돌아왔어요!"));
}