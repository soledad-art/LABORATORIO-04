// Fill out your copyright notice in the Description page of Project Settings.


#include "MuroFasma.h"

AMuroFasma::AMuroFasma()
{
	NombreMuro = "Muro Fasma";
	Resistencia = 50;
	bEsTangible = true;
	TiempoDeFase = 2.5f; // Segundos entre cada cambio
}

void AMuroFasma::BeginPlay()
{
	Super::BeginPlay();

	// Iniciamos el bucle de parpadeo
	GetWorldTimerManager().SetTimer(TimerFase, this, &AMuroFasma::AlternarFase, TiempoDeFase, true);
}

void AMuroFasma::Reaccionar()
{
	// Mensaje polimórfico
	FString Estado = bEsTangible ? TEXT("Sólido") : TEXT("Fantasma");
	GEngine->AddOnScreenDebugMessage(5, 1.0f, FColor::Purple,
		FString::Printf(TEXT("%s: Actualmente en estado %s"), *NombreMuro, *Estado));
}

void AMuroFasma::AlternarFase()
{
	bEsTangible = !bEsTangible;

	// ENCAPSULACIÓN: Manipulamos la malla heredada
	MallaMuro->SetVisibility(bEsTangible);

	if (bEsTangible)
	{
		MallaMuro->SetCollisionProfileName(TEXT("BlockAll"));
	}
	else
	{
		MallaMuro->SetCollisionProfileName(TEXT("NoCollision"));
	}
}