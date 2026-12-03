// Fill out your copyright notice in the Description page of Project Settings.


#include "CPP_BPFL_AAAAA.h"

int UCPP_BPFL_AAAAA::TakeDamate(int hp, int damage)
{
	return hp - damage;
}
int UCPP_BPFL_AAAAA::TakeHeal(int hp, int heal)
{
	return hp + heal;
}