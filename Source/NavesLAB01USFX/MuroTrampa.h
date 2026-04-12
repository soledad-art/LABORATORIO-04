// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Muro.h"
#include "MuroTrampa.generated.h"

/**
 * 
 */
UCLASS()
class NAVESLAB01USFX_API AMuroTrampa : public AMuro
{
	GENERATED_BODY()

public:
    AMuroTrampa();

    // POLIMORFISMO
    virtual void Reaccionar() override;

protected:
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaTime) override;

private:
    // Velocidad de movimiento (encapsulada)
    UPROPERTY(EditAnywhere)
    float VelocidadMovimiento;

    FVector Direccion;
};