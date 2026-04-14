// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ListaTemplate.h"
#include "GeneradorCamino.generated.h"

UCLASS()
class NAVESLAB01USFX_API AGeneradorCamino : public AActor
{
	GENERATED_BODY()

public:
	AGeneradorCamino();

protected:
	virtual void BeginPlay() override;

public:
	// Lista de bloques del camino
	TLista<class AMuro*> ListaCamino;

	// Función que genera el camino
	void CrearCaminoNivel();
};