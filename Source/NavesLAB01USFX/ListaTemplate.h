// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"

template <typename T>
class TNodo {
public:
    T Dato;
    TNodo<T>* Siguiente;

    TNodo(T _dato) : Dato(_dato), Siguiente(nullptr) {}
};

template <typename T>
class TLista {
private:
    TNodo<T>* Cabeza;
    int32 Cantidad;

public:
    TLista() : Cabeza(nullptr), Cantidad(0) {}

    ~TLista() {
        while (Cabeza) {
            TNodo<T>* Aux = Cabeza;
            Cabeza = Cabeza->Siguiente;
            delete Aux;
        }
    }

    void InsertarAlFinal(T _dato) {
        TNodo<T>* NuevoNodo = new TNodo<T>(_dato);
        if (!Cabeza) {
            Cabeza = NuevoNodo;
        }
        else {
            TNodo<T>* Aux = Cabeza;
            while (Aux->Siguiente) {
                Aux = Aux->Siguiente;
            }
            Aux->Siguiente = NuevoNodo;
        }
        Cantidad++;
    }

    TNodo<T>* GetCabeza() const { return Cabeza; }
    int32 GetCantidad() const { return Cantidad; }
};