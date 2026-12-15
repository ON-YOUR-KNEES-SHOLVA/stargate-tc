#include "extdll.h"
#include "util.h"
#include "cbase.h"
#include "monsters.h"
#include "weapons.h"
#include "nodes.h"
#include "player.h"
#include "gamerules.h"
#include "decals.h"

enum biglance_e {
	BIGLANCE_IDLE = 0,
	BIGLANCE_TIR1,
	BIGLANCE_DRAW,
	BIGLANCE_FIDGET,
	BIGLANCE_HOLSTER,
};

#define	LANCE_BODYHIT_VOLUME 128
#define	LANCE_WALLHIT_VOLUME 512

CBigLanceProj  *CBigLanceProj::CreateBigLanceProj ( Vector vecOrigin, Vector vecVelocity, Vector vecAngles, CBaseEntity *pOwner, CBigLanceJaffa *pLauncher )
{
	CBigLanceProj *pLanceProj = GetClassPtr( (CBigLanceProj *)NULL );

	UTIL_SetOrigin( pLanceProj->pev, vecOrigin );
	pLanceProj->pev->angles = (vecAngles-vecOrigin);
	pLanceProj->Spawn();
	pLanceProj->SetTouch( &CBigLanceProj::ProjTouch );
	pLanceProj->m_pLauncher = pLauncher;// qui est ce qui m a tire deja?? 
	//pLanceProj->m_pLauncher->m_cActiveRockets++;// register this missile as active for the launcher
	pLanceProj->pev->owner = pOwner->edict();
	if (pOwner->IsPlayer() )
		pLanceProj->m_pOwner = (CBasePlayer *)pOwner;
	//pLanceProj->pev->gravity = 0.0;
    pLanceProj->pev->velocity = pLanceProj->pev->velocity + (vecVelocity * 1.5);
	pLanceProj->vecCorrection = vecVelocity;
	pLanceProj->pev->rendermode = kRenderTransAlpha;
	pLanceProj->pev->renderamt = 0;
	pLanceProj->pev->scale = pLanceProj->pev->scale * 2;
	return pLanceProj;
}

CBigLanceProj  *CBigLanceProj::CreateTourrelleProj ( Vector vecOrigin, Vector vecAngles )
{
	CBigLanceProj *pLanceProj = GetClassPtr( (CBigLanceProj *)NULL );

	UTIL_SetOrigin( pLanceProj->pev, vecOrigin+vecAngles*20 );
	pLanceProj->pev->angles = vecAngles;
	
	pLanceProj->Spawn();
	pLanceProj->pev->velocity=vecAngles * 250;
	pLanceProj->SetTouch( &CBigLanceProj::ProjTouch );

	return pLanceProj;
}


//=========================================================
//=========================================================
void CBigLanceProj :: Spawn( void )
{
	Precache( );

	pev->movetype = MOVETYPE_BOUNCE;
	pev->solid = SOLID_BBOX;

	SET_MODEL(ENT(pev), "models/proj.mdl");
	UTIL_SetSize(pev, Vector( 0, 0, 0), Vector(0, 0, 0));
	UTIL_SetOrigin( pev, pev->origin );

	pev->classname = MAKE_STRING("big_lance_proj");

	SetThink( &CBigLanceProj ::EffectThink );
	SetTouch( &CBigLanceProj ::LanceTouch );

//	pev->angles.x -= 30;
	UTIL_MakeVectors( pev->angles );
//	pev->angles.x = -(pev->angles.x + 30);

	pev->velocity = pev->angles.Normalize()*320.0;/*gpGlobals->v_forward * 125 + gpGlobals->v_up * -56;*/
	pev->gravity = 0.01;

	accel0=(pev->velocity);
	a0=(pev->velocity).Length();
	pev->nextthink = gpGlobals->time + 0.1;

	pev->dmg = gSkillData.plrDmgLanceJaffa*3;
}

void CBigLanceProj :: EffectThink( void  )
{
	pev->effects |= EF_LIGHT;
	//m_flIgniteTime = gpGlobals->time;
	pev->nextthink = gpGlobals->time + 0.1;
	Accelere( );
}

void CBigLanceProj::Accelere( void )
{
	if ( (pev->velocity).Length()< 2000 )
		pev->velocity = pev->velocity + (accel0*(1000/a0));

	while ( (pev->velocity).Length()> 2000 )
        pev->velocity = pev->velocity * 0.8;

	if ( ((pev->velocity).Length() > 300) && !(trickle > 0))
	{
		trickle++;
		pev->velocity = pev->velocity - (vecCorrection * 1.5);
	}
}

//=========================================================
//=========================================================
void CBigLanceProj :: ProjTouch ( CBaseEntity *pOther )
{
	if (pOther==m_pOwner)
		return;

	//LanceTouch( pOther );
	TraceResult tr;
	Vector		vecSpot;// trace starts here!

	pev->enemy = pOther->edict();

	vecSpot = pev->origin - pev->velocity.Normalize() * 32;
	UTIL_TraceLine( vecSpot, vecSpot + pev->velocity.Normalize() * 64, ignore_monsters, ENT(pev), &tr );

	//impact filters
	/*CBasePlayer *pPlayer;       
	CBaseEntity *pObject = CBaseEntity::Instance( tr.pHit );
	
	if (pObject && pObject->IsPlayer())
	    pPlayer = (CBasePlayer *)pObject;

	if (pPlayer && pPlayer->m_IsShielded) // dont explode if player is shielded
	    return;*/

	Exploder( &tr, DMG_NEVERGIB );
}

void CBigLanceProj::Exploder( TraceResult *pTrace, int bitsDamageType )
{
	#ifndef CLIENT_DLL
	float		flRndSound;// sound randomizer

	pev->model = iStringNull;//invisible
	pev->solid = SOLID_NOT;// intangible
    pev->dmg = gSkillData.plrDmgLanceJaffa*2.0;
	pev->takedamage = DAMAGE_NO;

	// Pull out of the wall a bit
	if ( pTrace->flFraction != 1.0 )
	{
		pev->origin = pTrace->vecEndPos + (pTrace->vecPlaneNormal * (pev->dmg - 24) * 0.6);
	}

	int iContents = UTIL_PointContents ( pev->origin );
	
		CSprite *pSprx = CSprite::SpriteCreate( "sprites/fexplo1.spr", pev->origin, TRUE );
        pSprx->pev->frame = 1;
		pSprx->AnimateAndDie( 24 );
		pSprx->pev->scale += 5.0;
        pSprx->SetTransparency(kRenderTransAdd, 255, 255, 255, 255, kRenderFxNoDissipation);

	//new expldoe sound here
	entvars_t *pevOwner;
	if ( pev->owner )
		pevOwner = VARS( pev->owner );
	else
		pevOwner = NULL;

	pev->owner = NULL; // can't traceline attack owner if this is set

	if ( (pev->dmg!=60) && (pev->dmg!=50) )
	{
		if ( RANDOM_FLOAT( 0 , 1 ) < 0.5 )
		{
			UTIL_DecalTrace( pTrace, DECAL_SCORCH1 );
		}
		else
		{
			UTIL_DecalTrace( pTrace, DECAL_SCORCH2 );
		}
        RadiusDamage ( pev, pevOwner, pev->dmg, CLASS_NONE, bitsDamageType );
	}
	else
	{
        RadiusDamage ( pev, pevOwner, pev->dmg, CLASS_NONE, bitsDamageType );
	}
	flRndSound = RANDOM_FLOAT( 0 , 1 );

	switch ( RANDOM_LONG( 0, 2 ) )
	{
		case 0:	EMIT_SOUND(ENT(pev), CHAN_VOICE, "weapons/explo1.wav", 1.0, ATTN_NORM);	break;
		case 1:	EMIT_SOUND(ENT(pev), CHAN_VOICE, "weapons/explo2.wav", 1.0, ATTN_NORM);	break;
		case 2:	EMIT_SOUND(ENT(pev), CHAN_VOICE, "weapons/explode3.wav", 1.0, ATTN_NORM); break;
		case 3:	EMIT_SOUND(ENT(pev), CHAN_VOICE, "weapons/explode4.wav", 1.0, ATTN_NORM); break;
		case 4:	EMIT_SOUND(ENT(pev), CHAN_VOICE, "weapons/explode5.wav", 1.0, ATTN_NORM); break;
    }
	pev->effects |= EF_NODRAW;
	pev->velocity = g_vecZero;
	pev->nextthink = gpGlobals->time + 0.3;

	UTIL_Remove(this);
    #endif
}

//=========================================================
//=========================================================
void CBigLanceProj :: Precache( void )
{
	PRECACHE_MODEL("models/proj.mdl");
	PRECACHE_SOUND("weapons/explo1.wav");
	PRECACHE_SOUND("weapons/explo2.wav");
	PRECACHE_SOUND("weapons/explode3.wav");
	PRECACHE_SOUND("weapons/explode4.wav");
	PRECACHE_SOUND("weapons/explode5.wav");
	m_iExplode	= PRECACHE_MODEL( "sprites/fexplo.spr" );
}

LINK_ENTITY_TO_CLASS( big_lance_proj, CBigLanceProj );
LINK_ENTITY_TO_CLASS( weapon_glstaff, CBigLanceJaffa );

void CBigLanceJaffa::Spawn( )
{
	Precache( );
	m_iId = WEAPON_BIGLANCE;
	SET_MODEL(ENT(pev), "models/w_deathglider.mdl");

	m_iDefaultAmmo = LANCE_DEFAULT_GIVE;

	FallInit();// get ready to fall down.
}


void CBigLanceJaffa::Precache( void )
{
	PRECACHE_MODEL("models/v_deathglider.mdl");
	PRECACHE_MODEL("models/w_deathglider.mdl");
	PRECACHE_MODEL("models/p_deathglider.mdl");

	PRECACHE_SOUND ("weapons/tirlancegoa.wav");
	PRECACHE_SOUND ("weapons/lancegoavide.wav");

	m_usLance = PRECACHE_EVENT( 1, "events/biglance.sc" );
	
	UTIL_PrecacheOther( "big_lance_proj" );
}

int CBigLanceJaffa::GetItemInfo(ItemInfo *p)
{
	p->pszName = STRING(pev->classname);
	p->pszAmmo1 = "EnergieGL";
	p->iMaxAmmo1 = LANCE_MAX_CARRY;
	p->pszAmmo2 = NULL;
	p->iMaxAmmo2 = -1;
	p->iMaxClip = WEAPON_NOCLIP;
	p->iSlot = 3;
	p->iPosition = 5;
	p->iFlags = 5;
	p->iId = m_iId = WEAPON_BIGLANCE;
	p->iWeight = LANCE_WEIGHT+5;
	return 1;
}

BOOL CBigLanceJaffa::Deploy( )
{
	return DefaultDeploy( "models/v_deathglider.mdl", "models/p_deathglider.mdl", BIGLANCE_DRAW, "rpg"/*, 0*/ );
}

BOOL CBigLanceJaffa::IsUseable( void )
{
	return TRUE;
}

void CBigLanceJaffa::PrimaryAttack( void )
{
	if (m_pPlayer->gatetime > gpGlobals->time)
		return;

	if (m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType] <= 0)
	{
		return;
	}
		//m_pPlayer->SetAnimation( PLAYER_ATTACK1 );
	
	//PLAYBACK_EVENT( 0, m_pPlayer->edict(), m_usLance );

int flags;
#if defined( CLIENT_WEAPONS )
	flags = FEV_NOTHOST;
#else
	flags = 0;
#endif
	PLAYBACK_EVENT( flags, m_pPlayer->edict(), m_usLance );
	
	#ifndef CLIENT_DLL
    m_pPlayer->SnagInvis();
    #endif
	m_pPlayer->SetAnimation( PLAYER_ATTACK1 );



#ifndef CLIENT_DLL
	UTIL_MakeVectors( m_pPlayer->pev->v_angle );
	Vector vecSrc = m_pPlayer->GetGunPosition( );
	Vector vecAiming = gpGlobals->v_forward;

	TraceResult tr;
	UTIL_TraceLine ( vecSrc, vecSrc + vecAiming * 8192, dont_ignore_monsters, ENT(m_pPlayer->pev), &tr );

	CBigLanceProj::CreateBigLanceProj( vecSrc+vecAiming*20, m_pPlayer->pev->velocity, tr.vecEndPos, m_pPlayer, this );

	if (FBitSet(m_pPlayer->pev->flags,FL_DUCKING))
        m_pPlayer->stamina -= 10 + RANDOM_LONG(0,30);
	else
        m_pPlayer->stamina -= 30 + RANDOM_LONG(0,70);

	if (m_pPlayer->stamina < 0)
		m_pPlayer->TakeDamage( m_pPlayer->pev, m_pPlayer->pev, m_pPlayer->stamina - (m_pPlayer->stamina * 2), DMG_CLUB );

	m_pPlayer->UpdateStamina();

#endif
	
	m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 1.8;
	m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + UTIL_SharedRandomFloat( m_pPlayer->random_seed, 7, 10 );
	m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType]-=5;
	m_flRechargeTime = gpGlobals->time + 3.5;
}

void CBigLanceJaffa::SecondaryAttack( void )
{
	if (m_pPlayer->gatetime > gpGlobals->time)
		return;

}

void CBigLanceJaffa::Reload( void )
{
	if (m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType] >= LANCE_MAX_CARRY)
		return;

	while (m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType] < LANCE_MAX_CARRY && m_flRechargeTime < gpGlobals->time)
	{
		m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType]++;
		m_flRechargeTime += 2.0;
	}
}

void CBigLanceJaffa::WeaponIdle( void )
{
	Reload( );
	ResetEmptySound( );

	if ( m_flTimeWeaponIdle > UTIL_WeaponTimeBase() )
		return;

	int iAnim;
	float flRand = UTIL_SharedRandomFloat( m_pPlayer->random_seed, 0, 1 );
	if (flRand <= 0.75)
	{
		iAnim = BIGLANCE_IDLE;
		m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + UTIL_SharedRandomFloat( m_pPlayer->random_seed, 10, 15 );// how long till we do this again.
	}
	else 
	{
		iAnim = BIGLANCE_FIDGET;
		m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 75.0 / 30.0;
	}
	SendWeaponAnim( iAnim );

}

void CBigLanceJaffa::Holster( int skiplocal )
{
	m_pPlayer->m_flNextAttack = UTIL_WeaponTimeBase() + 0.5;
	if ( m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType] == 0)
		m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType]++;
	SendWeaponAnim( BIGLANCE_HOLSTER );
}
