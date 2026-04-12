// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Pippo.h"
#include "Pip2.generated.h"

/**
 * 
 */
UCLASS()
class NAVESLAB01USFX_API APip2 : public APippo
{
	GENERATED_BODY()

public:
	// Constructor
	APip2();

	// SOBRESCRITURA (Polimorfismo): Lógica de imitación
	virtual void AccionPrincipal(float DeltaTime) override;

private:
	/** ENCAPSULACIÓN: Datos privados que controlan el comportamiento del espejo */

	// Distancia en el eje X (Frente al jugador)
	UPROPERTY(EditAnywhere, Category = "Mimic")
	float OffsetX;

	// Qué tan rápido reacciona al movimiento del jugador
	UPROPERTY(EditAnywhere, Category = "Mimic")
	float VelocidadInterpolacion;
};

