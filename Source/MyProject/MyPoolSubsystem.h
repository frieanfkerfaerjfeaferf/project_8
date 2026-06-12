#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "MyPoolSubsystem.generated.h"

class APooledBullet;

UCLASS()
class MYPROJECT_API UMyPoolSubsystem : public UGameInstanceSubsystem
{
    GENERATED_BODY()

public:

    // 서브시스템이 시작될 때 자동으로 호출
    virtual void Initialize(FSubsystemCollectionBase& Collection) override;

    // 서브시스템이 끝날 때 자동으로 호출
    virtual void Deinitialize() override;

    // 미리 만드는 함수
    void InitPool(TSubclassOf<APooledBullet> BulletClass, int32 Count);

    //총알 꺼내는 함수
    APooledBullet* GetBulletFromPool(FVector Location, FRotator Rotation);

    // 총알을 돌려보내는 함수
    void ReturnBulletToPool(APooledBullet* Bullet);

private:

    
    UPROPERTY()
    TArray<APooledBullet*> BulletPool;
};