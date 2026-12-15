//Stargate TC

#include "extdll.h"
#include "util.h"
#include "cbase.h"
#include "monsters.h"
#include "weapons.h"
#include "nodes.h"
#include "player.h"

extern int Endo_distance3d(Vector first, Vector second);

enum zat_e {
	ZAT_IDLE = 0,
	ZAT_TIR1,
	ZAT_DRAW,
	ZAT_HOLSTER,
	ZAT_FIDGET,
};

/*#ifndef CLIENT_DLL

LINK_ENTITY_TO_CLASS( impact_sprite, CImpactSprite );

//=========================================================
//=========================================================
CImpactSprite *CImpactSprite::CreateImpact( float time, int spriteId )
{
	CImpactSprite *pImpact = GetClassPtr( (CImpactSprite *)NULL );
	pImpact->spriteId=spriteId;

	pImpact->Spawn();
	pImpact->pev->classname = MAKE_STRING("impact_sprite");
	pImpact->pev->effects &= ~EF_NODRAW;
	pImpact->pev->nextthink = gpGlobals->time + time;
	
	return pImpact;
}

//=========================================================
//=========================================================
void CImpactSprite::Spawn( void )
{
	Precache( );
	pev->movetype = MOVETYPE_NONE;
	pev->solid = SOLID_NOT;

	pev->rendermode = kRenderGlow;
	pev->renderfx = kRenderFxNoDissipation;
	pev->renderamt = 255;
	pev->framerate = 10;
	if (spriteId == 1)
		SET_MODEL(ENT(pev), "sprites/zatimpact.spr");
	else
		SET_MODEL(ENT(pev), "sprites/zarimpact.spr");

	UTIL_SetOrigin( pev, pev->origin );
};

void CImpactSprite::Think( void )
{
	SetThink( NULL );
	pev->nextthink=-1;
	UTIL_Remove( this );
}

void CImpactSprite::Precache( void )
{
};

#endif*/

LINK_ENTITY_TO_CLASS( weapon_zat, CZat );

BOOL CZat::IsUseable( void )
{
		return TRUE;
}

void CZat::Spawn( )
{
	//pev->classname = MAKE_STRING("weapon_zat"); // hack to allow for old names
	Precache( );
	m_iId = WEAPON_ZAT;
	SET_MODEL(ENT(pev), "models/w_zat.mdl");

	m_iDefaultAmmo = ZAT_DEFAULT_GIVE;

	FallInit();// get ready to fall down.
}


void CZat::Precache( void )
{
	PRECACHE_MODEL("models/v_zat.mdl");
	PRECACHE_MODEL("models/w_zat.mdl");
	PRECACHE_MODEL("models/p_zat.mdl");

//	PRECACHE_MODEL("sprites/zattir.spr");
//	PRECACHE_MODEL("sprites/zattir2.spr");
//	PRECACHE_MODEL("sprites/zatimpact.spr");
	//m_iShell = PRECACHE_MODEL ("models/shell.mdl");

	PRECACHE_SOUND ("weapons/zatvide.wav");
	//PRECACHE_SOUND ("weapons/zatmad.wav");
	PRECACHE_SOUND ("weapons/zatimpact.wav");

	PRECACHE_MODEL("sprites/zatimpact.spr");
	PRECACHE_MODEL("sprites/zarimpact.spr");

	UTIL_PrecacheOther( "impact_sprite" );

	m_iBeam = PRECACHE_MODEL( "sprites/zattir.spr");

	m_usZata = PRECACHE_EVENT( 1, "events/zata.sc" );
	m_usZatb = PRECACHE_EVENT( 1, "events/zatb.sc" );
}

int CZat::GetItemInfo(ItemInfo *p)
{
	p->pszName = STRING(pev->classname);
	p->pszAmmo1 = "Energie2";
	p->iMaxAmmo1 = ZAT_MAX_CARRY;
	p->pszAmmo2 = NULL;
	p->iMaxAmmo2 = -1;
	p->iMaxClip = WEAPON_NOCLIP;
	p->iSlot = 1;
	p->iPosition = 2;
	p->iFlags = 5;
	p->iId = m_iId = WEAPON_ZAT;
	p->iWeight = ZAT_WEIGHT;
	return 1;
}

BOOL CZat::Deploy( )
{
	//onehanded
    m_pPlayer->ammomode = 1;
	m_pPlayer->maxammo = ZAT_MAX_CARRY;
	return DefaultDeploy( "models/v_zat.mdl", "models/p_zat.mdl", ZAT_DRAW, "onehanded", 0, TeamNumberx() );
}

void CZat::PrimaryAttack( void )
{
	if (m_pPlayer->gatetime > gpGlobals->time)
		return;

	if (m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType] < 5)
	{
		m_pPlayer->m_iWeaponVolume = QUIET_GUN_VOLUME;
		EMIT_SOUND(ENT(m_pPlayer->pev), CHAN_WEAPON, "weapons/zatvide.wav", 0.8, ATTN_NORM);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.5;
		return;
	}
    Vector AimSet=m_pPlayer->pev->v_angle;
    //int m_zatoffset = CVAR_GET_FLOAT("mp_zatoffset");

	if (RANDOM_LONG(0,1) > 0)
		AimSet.x += (RANDOM_LONG(0,18)/10);
    else
		AimSet.x -= (RANDOM_LONG(0,18)/10);

	if (RANDOM_LONG(0,1) > 0)
		AimSet.y += (RANDOM_LONG(0,18)/10);
    else
		AimSet.y -= (RANDOM_LONG(0,18)/10);

	if (RANDOM_LONG(0,1) > 0)
		AimSet.z += (RANDOM_LONG(0,18)/10);
    else
		AimSet.z -= (RANDOM_LONG(0,18)/10);

		int flags;
    #if defined( CLIENT_WEAPONS )
	    flags = FEV_NOTHOST;
    #else
	    flags = 0;
    #endif

	UTIL_MakeVectors( AimSet );
	Vector vecSrc = m_pPlayer->GetGunPosition( );
	Vector vecAiming = gpGlobals->v_forward;
	Vector vecDir = m_pPlayer->FireBulletsPlayer( 1, vecSrc, vecAiming, Vector( 0.01, 0.01, 0.01
		), 8192, BULLET_PLAYER_ZAT, 0, 0, m_pPlayer->pev, m_pPlayer->random_seed );

	Vector AimSetalt;
	AimSetalt.x = m_pPlayer->pev->angles.x;
	AimSetalt.y = AimSet.y;
	AimSetalt.z = AimSet.z;

    if (Primed < 1)
	   PLAYBACK_EVENT_FULL( FEV_NOTHOST | FEV_RELIABLE, m_pPlayer->edict(), m_usZata, 0.01, (float *)&vecSrc, (float *)&AimSetalt, 0.0, 0.0, 0, 0, 0, 1 );
    else
	   PLAYBACK_EVENT_FULL( FEV_NOTHOST | FEV_RELIABLE, m_pPlayer->edict(), m_usZatb, 0.01, (float *)&vecSrc, (float *)&AimSetalt, 0.0, 0.0, 0, 0, 0, 1 );

	Primed = 5;
	m_pPlayer->SetAnimation( PLAYER_ATTACK1 );

	m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType]-=5;
		
	if (m_pPlayer->pev->flags & FL_INWATER)  //if player is in water when they fire zap them also
	{
		#ifndef CLIENT_DLL
		MESSAGE_BEGIN( MSG_PVS, SVC_TEMPENTITY, m_pPlayer->pev->origin);
		WRITE_BYTE(TE_DLIGHT);
		WRITE_COORD(m_pPlayer->pev->origin.x);	// X
		WRITE_COORD(m_pPlayer->pev->origin.y);	// Y
		WRITE_COORD(m_pPlayer->pev->origin.z);	// Z
		WRITE_BYTE( 10 );		// radius * 0.1
		WRITE_BYTE( 0 );		// r
		WRITE_BYTE( 138 );		// g
		WRITE_BYTE( 179 );		// b
		WRITE_BYTE( 12 );		// time * 10
		WRITE_BYTE( 0 );		// decay * 0.1
	    MESSAGE_END( );

        #endif
        m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.5;
		m_pPlayer->TakeDamage( m_pPlayer->pev, m_pPlayer->pev, 30, DMG_SHOCK );
	}

#ifndef CLIENT_DLL
		UTIL_MakeVectors( AimSet );
		vecSrc = m_pPlayer->GetGunPosition( );
		vecAiming = gpGlobals->v_forward;

		TraceResult tr;
		UTIL_TraceLine ( vecSrc, vecSrc + vecAiming * 8192, dont_ignore_monsters, ENT(m_pPlayer->pev), &tr );

		CBaseEntity *pObject = CBaseEntity::Instance( tr.pHit );
	    RadiusDamage( tr.vecEndPos, pObject->pev, m_pPlayer->pev, 3, 20, CLASS_NONE, DMG_BURN );
     	
		//burn corpse
        CBaseEntity *pEntityxbb = NULL;
		while ((pEntityxbb = UTIL_FindEntityByClassname( pEntityxbb, "corpse" )) != NULL)
		{
			if (Endo_distance3d(pEntityxbb->pev->origin, tr.vecEndPos) < 40)
			{
                pEntityxbb->pev->rendermode = kRenderTransAlpha;
                pEntityxbb->pev->renderamt = 0;
				pEntityxbb->pev->origin = Vector(4096,4096,4096);
			}
		}
		pEntityxbb = NULL;
		while ((pEntityxbb = UTIL_FindEntityByClassname( pEntityxbb, "monster_tac" )) != NULL)
		{
			if (Endo_distance3d(pEntityxbb->pev->origin, tr.vecEndPos) < 25 && pEntityxbb->pev->team != m_pPlayer->pev->team)
		        UTIL_Remove( pEntityxbb );
		}
		pEntityxbb = NULL;
		while ((pEntityxbb = UTIL_FindEntityByClassname( pEntityxbb, "monster_mine" )) != NULL)
		{
			if (Endo_distance3d(pEntityxbb->pev->origin, tr.vecEndPos) < 25 && pEntityxbb->pev->team != m_pPlayer->pev->team)
		        UTIL_Remove( pEntityxbb );
		}
		pEntityxbb = NULL;
		while ((pEntityxbb = UTIL_FindEntityByClassname( pEntityxbb, "monster_satchel" )) != NULL)
		{
			if (Endo_distance3d(pEntityxbb->pev->origin, tr.vecEndPos) < 25 && pEntityxbb->pev->team != m_pPlayer->pev->team && pEntityxbb->pev->takedamage != DAMAGE_NO)
		        UTIL_Remove( pEntityxbb );
		}
        //
		if (!pObject || !pObject->IsAlive())
		{
		CSprite *pSpr = CSprite::SpriteCreate( "sprites/zatimpact.spr", tr.vecEndPos, TRUE );
        pSpr->AnimateAndDie( 12 );
        pSpr->SetTransparency(kRenderGlow, 255, 255, 255, 200, kRenderFxNoDissipation);
		
		EMIT_SOUND_DYN( ENT(pSpr->pev), CHAN_BODY, "weapons/zatimpact.wav", 0.7, ATTN_NORM, 0, 100 + RANDOM_LONG(-5,5) );
		
		MESSAGE_BEGIN( MSG_PVS, SVC_TEMPENTITY, pSpr->pev->origin);
		WRITE_BYTE(TE_DLIGHT);
		WRITE_COORD(pSpr->pev->origin.x);	// X
		WRITE_COORD(pSpr->pev->origin.y);	// Y
		WRITE_COORD(pSpr->pev->origin.z);	// Z
		WRITE_BYTE( 10 );		// radius * 0.1
		WRITE_BYTE( 0 );		// r
		WRITE_BYTE( 138 );		// g
		WRITE_BYTE( 179 );		// b
		WRITE_BYTE( 12 );		// time * 10
		WRITE_BYTE( 0 );		// decay * 0.1
	    MESSAGE_END( );
		}
        m_pPlayer->SnagInvis();
#endif
	
	m_flRechargeTime = gpGlobals->time + 0.8;
	m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.5;
	m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + UTIL_SharedRandomFloat( m_pPlayer->random_seed, 10, 15 );
	

}

void CZat::Reload( void )
{
	if (m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType] >= ZAT_MAX_CARRY)
		return;

    if (Primed > 0 && (m_flRechargeTime < gpGlobals->time))
		Primed--;

	while (m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType] < ZAT_MAX_CARRY && m_flRechargeTime < gpGlobals->time)
	{
		m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType]++;
		m_flRechargeTime += 0.4;
	}
}

void CZat::WeaponIdle( void )
{
	Reload( );
	ResetEmptySound( );

	if ( m_flTimeWeaponIdle > UTIL_WeaponTimeBase() )
		return;
	
	if ( m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType] )
	{
		int iAnim;
		float flRand = UTIL_SharedRandomFloat( m_pPlayer->random_seed, 0, 1 );
		if (flRand <= 0.75)
		{
			iAnim = ZAT_IDLE;
			m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + UTIL_SharedRandomFloat( m_pPlayer->random_seed, 10, 15 );// how long till we do this again.
		}
		else 
		{
			iAnim = ZAT_FIDGET;
			m_pPlayer->m_iWeaponVolume = QUIET_GUN_VOLUME;
			//EMIT_SOUND(ENT(m_pPlayer->pev), CHAN_WEAPON, "weapons/zatmad.wav", 0.8, ATTN_NORM);
		
			m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 75.0 / 30.0;
		}

		SendWeaponAnim( iAnim, 0, TeamNumberx() );
	}
	//SendWeaponAnim( ZAT_IDLE );
}
