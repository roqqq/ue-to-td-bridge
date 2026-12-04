#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "UeTdBridgeComponent.generated.h"

class UOSCClient;

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class UETDBRIDGE_API UUeTdBridgeComponent : public UActorComponent
{
    GENERATED_BODY()
public:
    UUeTdBridgeComponent();

    UPROPERTY(EditAnywhere, Category="UeTd") FString Ip = TEXT("127.0.0.1");
    UPROPERTY(EditAnywhere, Category="UeTd") int32 Port = 7001;
    UPROPERTY(EditAnywhere, Category="UeTd") FString Id = TEXT("ball");
    UPROPERTY(EditAnywhere, Category="UeTd", meta=(ClampMin="1", ClampMax="120")) float Rate = 30.f;
    UPROPERTY(EditAnywhere, Category="UeTd") bool bSendHeartbeat = false;
    /** Envia /ue/cam/main con la camara del jugador */
    UPROPERTY(EditAnywhere, Category="UeTd") bool bSendCamera = false;

    UFUNCTION(BlueprintCallable, Category="UeTd")
    void SendEvent(const FString& Name, float Value, const FString& Json);

    virtual void BeginPlay() override;
    virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* Fn) override;

private:
    UPROPERTY() TObjectPtr<UOSCClient> Client;
    float SendTimer = 0.f;
    float BeatTimer = 0.f;
};
