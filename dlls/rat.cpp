/***
*
*	Copyright (c) 1996-2002, Valve LLC. All rights reserved.
*	
*	This product contains software technology licensed from Id 
*	Software, Inc. ("Id Technology").  Id Technology (c) 1996 Id Software, Inc. 
*	All Rights Reserved.
*
*   This source code contains proprietary and confidential information of
*   Valve LLC and its suppliers.  Access to this code is restricted to
*   persons who have executed a written SDK license with Valve.  Any access,
*   use or distribution of this code by or to any unlicensed person is illegal.
*
****/
//=========================================================
// rat - environmental monster
//=========================================================

#include	"extdll.h"
#include	"util.h"
#include	"cbase.h"
#include	"monsters.h"
#include	"schedule.h"
#include    "weapons.h"


extern int Endo_distance3d(Vector first, Vector second);
extern float Endo_distance1d(int first, int second);

class CRat : public CBaseMonster
{
public:
	void Spawn( void );
	void Precache( void );
	void SetYawSpeed( void );
	void Think( void );
	int  Classify ( void );

	int x_spin, y_spin, z_spin;
	float effecttime, minsoundtime, attacksoundtime;
	int type;
};
LINK_ENTITY_TO_CLASS( monster_skull, CRat );

//=========================================================
// Classify - indicates this monster's place in the 
// relationship table.
//=========================================================
int	CRat :: Classify ( void )
{
	return CLASS_NONE;
}

//=========================================================
// SetYawSpeed - allows each sequence to have a different
// turn rate associated with it.
//=========================================================
void CRat :: SetYawSpeed ( void )
{
	int ys;

	switch ( m_Activity )
	{
	case ACT_IDLE:
	default:
		ys = 45;
		break;
	}

	pev->yaw_speed = ys;
}

//=========================================================
// Spawn
//=========================================================
void CRat :: Spawn()
{
	Precache( );

	SET_MODEL(ENT(pev), "models/Bleachbones.mdl");
	UTIL_SetSize( pev, Vector( -12, -12, 0 ), Vector( 12, 12, 24 ) );

	pev->solid			= SOLID_BBOX;
	pev->movetype		= MOVETYPE_NOCLIP;
	m_bloodColor		= DONT_BLEED;
	pev->health			= 50;
	pev->takedamage     = DAMAGE_AIM;
	pev->view_ofs		= Vector ( 0, 0, 6 );// position of the eyes relative to monster's origin.
	m_flFieldOfView		= 0.5;// indicates the width of this monster's forward view cone ( as a dotproduct result )
	m_MonsterState		= MONSTERSTATE_NONE;
    pev->rendermode     = kRenderTransAdd;
	pev->renderamt      = 100;
	pev->maxspeed       = 400;

	pev->nextthink = gpGlobals->time + 0.5;
	MonsterInit();
}

//=========================================================
// Precache - precaches all resources this monster needs
//=========================================================
void CRat :: Precache()
{
	PRECACHE_MODEL("models/Bleachbones.mdl");

	PRECACHE_SOUND("misc/skull_attack1.wav");
	PRECACHE_SOUND("misc/skull_attack2.wav");

	PRECACHE_SOUND("misc/skull_idle1.wav");
	PRECACHE_SOUND("misc/skull_idle2.wav");
	PRECACHE_SOUND("misc/skull_idle3.wav");
}	

//=========================================================
// AI Schedules Specific to this monster
//=========================================================

void CRat :: Think( void )
{
	pev->movetype = MOVETYPE_NOCLIP;

	if (!x_spin)
		x_spin = RANDOM_LONG(1,2);
	if (!y_spin)
		y_spin = RANDOM_LONG(1,2);
	if (!z_spin)
		z_spin = RANDOM_LONG(1,2);
/*
	if (!type)
		type = RANDOM_FLOAT(1,3);*/
/*
	if (type == 2)
	{
		pev->maxspeed = 500;
		pev->rendercolor.x = 255;
		pev->rendercolor.y = 0;
		pev->rendercolor.z = 0;
	}*//*
	else if (type == 3)
	{*/
 		pev->rendercolor.x = 0;
		pev->rendercolor.y = 0;
		pev->rendercolor.z = 255;
//	}

		if (x_spin == 1) { pev->angles.x += 5; pev->v_angle.x += 5; }
		if (x_spin == 2) { pev->angles.x -= 5; pev->v_angle.x -= 5; }

		if (y_spin == 1) { pev->angles.y += 5; pev->v_angle.y += 5; }
		if (y_spin == 2) { pev->angles.y -= 5; pev->v_angle.y -= 5; }

		if (z_spin == 1) { pev->angles.z += 5; pev->v_angle.z += 5; }
		if (z_spin == 2) { pev->angles.z -= 5; pev->v_angle.z -= 5; }

	CBaseEntity *pMooz=NULL;
	CBaseEntity *pTarget=NULL;
	int closest=9000;

	if (effecttime < gpGlobals->time)
	{
    MESSAGE_BEGIN( MSG_PVS, SVC_TEMPENTITY, pev->origin );
    WRITE_BYTE( TE_SPRITE );
    WRITE_COORD( pev->origin.x );
    WRITE_COORD( pev->origin.y );
    WRITE_COORD( pev->origin.z );
    WRITE_SHORT( g_sModelIndexNarco );
    WRITE_BYTE( (100 - 50) * 0.70 ); // scale * 10
    WRITE_BYTE( 12 ); // framerate
    MESSAGE_END();

	MESSAGE_BEGIN( MSG_PVS, SVC_TEMPENTITY, pev->origin );  //push area lit
	WRITE_BYTE(TE_DLIGHT);
	WRITE_COORD(pev->origin.x);	// X
	WRITE_COORD(pev->origin.y);	// Y
	WRITE_COORD(pev->origin.z);	// Z
	WRITE_BYTE( 10 );		// radius * 0.1
	WRITE_BYTE( 204 );		// r
	WRITE_BYTE( 157 );		// g
	WRITE_BYTE( 255 );		// b
	WRITE_BYTE( 5 );		// time * 10
	WRITE_BYTE( 0 );		// decay * 0.1
	MESSAGE_END( );

	effecttime = gpGlobals->time + 0.3;

    while ((pMooz = UTIL_FindEntityByClassname( pMooz, "player" )) != NULL)
	{
		if (pMooz->IsAlive() && pMooz->IsPlayer())
		{
		    //pev->owner = pMooz->edict();

        if (Endo_distance3d(pev->origin, pMooz->pev->origin) < closest)
		{
            pTarget = pMooz;
            closest = Endo_distance3d(pev->origin, pMooz->pev->origin);
		}

		if (pKillThis && pKillThis == pMooz)
		{
			pTarget = pMooz;
			closest = 0;
		}

		if (Endo_distance3d(pev->origin, pMooz->pev->origin) < 30)
		{
		/*	if (type < 3)*/
                pMooz->TakeDamage( pev, pMooz->pev, 30, DMG_BURN );
		/*	else
                pMooz->TakeDamage( pev, VARS( pev->owner ), 200, DMG_BURN );*/

			pMooz->TakeDamage( pev, pMooz->pev, 1, DMG_PARALYZE );
            pMooz->pev->rendermode = kRenderTransAdd;
	        pMooz->pev->renderamt  = 100;
            attacksoundtime = gpGlobals->time + 0.5;
            minsoundtime = gpGlobals->time + 0.01;
		}
		}
	}

    if (pTarget != NULL)
	{
    int speeded;

	if (Endo_distance1d(pTarget->pev->origin.x, pev->origin.x) > pev->maxspeed)
	    speeded = pev->maxspeed;
	else
        speeded = (int)Endo_distance1d(pTarget->pev->origin.x, pev->origin.x);

	if (pTarget->pev->origin.x > pev->origin.x)
        pev->velocity.x = speeded;
    if (pTarget->pev->origin.x < pev->origin.x)
        pev->velocity.x = speeded - (speeded*2);

	if (Endo_distance1d(pTarget->pev->origin.y, pev->origin.y) > pev->maxspeed)
	    speeded = pev->maxspeed;
	else
        speeded = (int)Endo_distance1d(pTarget->pev->origin.y, pev->origin.y);

	if (pTarget->pev->origin.y > pev->origin.y)
        pev->velocity.y = speeded;
    if (pTarget->pev->origin.y < pev->origin.y)
        pev->velocity.y = speeded - (speeded*2);

	if (Endo_distance1d(pTarget->pev->origin.z, pev->origin.z) > pev->maxspeed)
	    speeded = pev->maxspeed;
	else
        speeded = (int)Endo_distance1d(pTarget->pev->origin.z, pev->origin.z);

	if (pTarget->pev->origin.z > pev->origin.z)
        pev->velocity.z = speeded;
    if (pTarget->pev->origin.z < pev->origin.z)
        pev->velocity.z = speeded - (speeded*2);
	}

	pMooz = NULL;
	bool scatter;
	while ((pMooz = UTIL_FindEntityByClassname( pMooz, "monster_skull" )) != NULL)
         if (pMooz != this && Endo_distance3d(pMooz->pev->origin, pev->origin) < 65)
			 scatter = true;

	if (scatter && closest > 100)
	{
		pev->velocity.x = RANDOM_LONG(0,200)-100;
		pev->velocity.y = RANDOM_LONG(0,200)-100;
		pev->velocity.z = RANDOM_LONG(0,200)-100;
	}

    if (minsoundtime < gpGlobals->time)
	{
		if (attacksoundtime < gpGlobals->time)
		{
        switch (RANDOM_LONG(1,3))
		{
		case 1:
            EMIT_SOUND(ENT(pev), CHAN_BODY, "misc/skull_idle1.wav", 1, ATTN_NORM);
			minsoundtime = gpGlobals->time + 2.0;
			break;
		case 2:
            EMIT_SOUND(ENT(pev), CHAN_BODY, "misc/skull_idle2.wav", 1, ATTN_NORM);
			minsoundtime = gpGlobals->time + 2.0;
			break;
		case 3:
            EMIT_SOUND(ENT(pev), CHAN_BODY, "misc/skull_idle3.wav", 1, ATTN_NORM);
			minsoundtime = gpGlobals->time + 2.0;
			break;
		}
        minsoundtime += RANDOM_LONG(1,50)*0.1;
		}
		else
		{
			if (RANDOM_LONG(0,1) > 0)
			{
                EMIT_SOUND(ENT(pev), CHAN_BODY, "misc/skull_attack1.wav", 1, ATTN_NORM);
				minsoundtime = gpGlobals->time + 2.5;
			}
            else
			{
                EMIT_SOUND(ENT(pev), CHAN_BODY, "misc/skull_attack2.wav", 1, ATTN_NORM);
				minsoundtime = gpGlobals->time + 4.5;
			}
		}
	}
	}

    pev->nextthink = gpGlobals->time + 0.1;
}