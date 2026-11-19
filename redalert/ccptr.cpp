//
// Copyright 2020 Electronic Arts Inc.
//
// TiberianDawn.DLL and RedAlert.dll and corresponding source code is free
// software: you can redistribute it and/or modify it under the terms of
// the GNU General Public License as published by the Free Software Foundation,
// either version 3 of the License, or (at your option) any later version.

// TiberianDawn.DLL and RedAlert.dll and corresponding source code is distributed
// in the hope that it will be useful, but with permitted additional restrictions
// under Section 7 of the GPL. See the GNU General Public License in LICENSE.TXT
// distributed with this program. You should have received a copy of the
// GNU General Public License along with permitted additional restrictions
// with this program. If not, see https://github.com/electronicarts/CnC_Remastered_Collection

/* $Header: /CounterStrike/CCPTR.CPP 1     3/03/97 10:24a Joe_bostic $ */
/***********************************************************************************************
 ***              C O N F I D E N T I A L  ---  W E S T W O O D  S T U D I O S               ***
 ***********************************************************************************************
 *                                                                                             *
 *                 Project Name : Command & Conquer                                            *
 *                                                                                             *
 *                    File Name : CCPTR.CPP                                                    *
 *                                                                                             *
 *                   Programmer : Joe L. Bostic                                                *
 *                                                                                             *
 *                   Start Date : 06/07/96                                                     *
 *                                                                                             *
 *                  Last Update : July 6, 1996 [JLB]                                           *
 *                                                                                             *
 *---------------------------------------------------------------------------------------------*
 * Functions:                                                                                  *
 *   CCPtr<T>::operator > -- Greater than comparison operator.                                 *
 * - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - */

#include "function.h"

// "template class" already instantiates the constructor; MIPSpro rejects
// instantiating it a second time.
#if defined(__sgi) && !defined(__GNUC__) && !defined(__clang__)
#define CCPTR_CTOR_INSTANTIATION(T)
#else
#define CCPTR_CTOR_INSTANTIATION(T) template CCPtr<T>::CCPtr(T*);
#endif

template class CCPtr<AircraftClass>;
CCPTR_CTOR_INSTANTIATION(AircraftClass)
template class CCPtr<AircraftTypeClass>;
CCPTR_CTOR_INSTANTIATION(AircraftTypeClass)
template class CCPtr<AnimClass>;
CCPTR_CTOR_INSTANTIATION(AnimClass)
template class CCPtr<AnimTypeClass>;
CCPTR_CTOR_INSTANTIATION(AnimTypeClass)
template class CCPtr<BuildingClass>;
CCPTR_CTOR_INSTANTIATION(BuildingClass)
template class CCPtr<BuildingTypeClass>;
CCPTR_CTOR_INSTANTIATION(BuildingTypeClass)
template class CCPtr<BulletClass>;
CCPTR_CTOR_INSTANTIATION(BulletClass)
template class CCPtr<BulletTypeClass>;
CCPTR_CTOR_INSTANTIATION(BulletTypeClass)
template class CCPtr<FactoryClass>;
CCPTR_CTOR_INSTANTIATION(FactoryClass)
template class CCPtr<HouseClass>;
CCPTR_CTOR_INSTANTIATION(HouseClass)
template class CCPtr<HouseTypeClass>;
CCPTR_CTOR_INSTANTIATION(HouseTypeClass)
template class CCPtr<InfantryClass>;
CCPTR_CTOR_INSTANTIATION(InfantryClass)
template class CCPtr<InfantryTypeClass>;
CCPTR_CTOR_INSTANTIATION(InfantryTypeClass)
template class CCPtr<OverlayClass>;
CCPTR_CTOR_INSTANTIATION(OverlayClass)
template class CCPtr<OverlayTypeClass>;
CCPTR_CTOR_INSTANTIATION(OverlayTypeClass)
template class CCPtr<SmudgeClass>;
CCPTR_CTOR_INSTANTIATION(SmudgeClass)
template class CCPtr<SmudgeTypeClass>;
CCPTR_CTOR_INSTANTIATION(SmudgeTypeClass)
template class CCPtr<TeamClass>;
CCPTR_CTOR_INSTANTIATION(TeamClass)
template class CCPtr<TeamTypeClass>;
CCPTR_CTOR_INSTANTIATION(TeamTypeClass)
template class CCPtr<TemplateClass>;
CCPTR_CTOR_INSTANTIATION(TemplateClass)
template class CCPtr<TemplateTypeClass>;
CCPTR_CTOR_INSTANTIATION(TemplateTypeClass)
template class CCPtr<TerrainClass>;
CCPTR_CTOR_INSTANTIATION(TerrainClass)
template class CCPtr<TerrainTypeClass>;
CCPTR_CTOR_INSTANTIATION(TerrainTypeClass)
template class CCPtr<TriggerClass>;
CCPTR_CTOR_INSTANTIATION(TriggerClass)
template class CCPtr<TriggerTypeClass>;
CCPTR_CTOR_INSTANTIATION(TriggerTypeClass)
template class CCPtr<UnitClass>;
CCPTR_CTOR_INSTANTIATION(UnitClass)
template class CCPtr<UnitTypeClass>;
CCPTR_CTOR_INSTANTIATION(UnitTypeClass)
template class CCPtr<VesselClass>;
CCPTR_CTOR_INSTANTIATION(VesselClass)
template class CCPtr<VesselTypeClass>;
CCPTR_CTOR_INSTANTIATION(VesselTypeClass)
template class CCPtr<WarheadTypeClass>;
CCPTR_CTOR_INSTANTIATION(WarheadTypeClass)
template class CCPtr<WeaponTypeClass>;
CCPTR_CTOR_INSTANTIATION(WeaponTypeClass)

template <class T> FixedIHeapClass* CCPtr<T>::Heap = NULL;

/*
**	These member functions for the CCPtr class cannot be declared inside the
**	class definition since they could refer to other objects that themselves
**	contain CCPtr objects. The recursive nature of this type of declaration
**	is not handled by Watcom, hence the body declaration is dislocated here.
*/
template <class T>
CCPtr<T>::CCPtr(T* ptr)
    : ID(-1)
{
    if (ptr != NULL) {
        ID = ptr->ID;
    }
}

/***********************************************************************************************
 * CCPtr<T>::operator > -- Greater than comparison operator.                                   *
 *                                                                                             *
 *    This will compare two pointer value to see if the left hand value is greater than the    *
 *    right hand. The values are compared by comparing based on their Name() functions.        *
 *                                                                                             *
 * INPUT:   rvalue   -- The right handle CCPtr value.                                          *
 *                                                                                             *
 * OUTPUT:  Is the left hand value greater than the right hand value?                          *
 *                                                                                             *
 * WARNINGS:   The values pointed to by CCPtr must have a Name() function defined.             *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   07/06/1996 JLB : Created.                                                                 *
 *=============================================================================================*/
template <class T> bool CCPtr<T>::operator>(CCPtr<T> const& rvalue) const
{
    return (stricmp((*this)->Name(), rvalue->Name()) > 0);
}