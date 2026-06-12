#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "MyPoolSubsystem.h"
#include "PooledBullet.h"
#include "MyProjectGameMode.generated.h"

UCLASS()
class MYPROJECT_API AMyProjectGameMode : public AGameModeBase
{
    GENERATED_BODY()

public:
    virtual void BeginPlay() override;

    // 블루프린트에서 총알 클래스 지정할 변수
    UPROPERTY(EditDefaultsOnly, Category = "Pool")
    TSubclassOf<APooledBullet> BulletClassToPool;
};