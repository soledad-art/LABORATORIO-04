// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Enemigo.h"
#include "EnemigoEspecializado.generated.h"

/**
 * 
 */
UCLASS()
class NAVESLAB01USFX_API AEnemigoEspecializado : public AEnemigo
{
	GENERATED_BODY()

public:
	AEnemigoEspecializado();

	float VelocidadRotacion = 50.0f;

	// Polimorfismo: Añadimos rotación al movimiento base
	virtual void Mover(float DeltaTime) override;
};