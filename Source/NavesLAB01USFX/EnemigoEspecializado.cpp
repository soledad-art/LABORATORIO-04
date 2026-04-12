// Fill out your copyright notice in the Description page of Project Settings.


#include "EnemigoEspecializado.h"

AEnemigoEspecializado::AEnemigoEspecializado() {
	VelocidadMovimiento = 120.0f;
}

void AEnemigoEspecializado::Mover(float DeltaTime) {
	// Girar la nave mientras se mueve
	AddActorLocalRotation(FRotator(0, VelocidadRotacion * DeltaTime, 0));

	// Ejecutar movimiento de ruta del abuelo (AEnemigo)
	Super::Mover(DeltaTime);
}