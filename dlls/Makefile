#
# Half-Life Full SDK 2.3 hl_i386.so Makefile for x86 Linux
#
# October 2002 by Leon Hartwig (hartwig@valvesoftware.com)
#

DLLNAME=stc

ARCH=i386

#make sure this is the correct compiler for your system
CC=gcc

DLL_SRCDIR=.
ENGINE_SRCDIR=../engine
COMMON_SRCDIR=../common
WPN_SHARED_SRCDIR=./wpn_shared
PM_SHARED_SRCDIR=../pm_shared
GAME_SHARED_SRCDIR=../game_shared

DLL_OBJDIR=$(DLL_SRCDIR)/obj
WPN_SHARED_OBJDIR=$(WPN_SHARED_SRCDIR)/obj
PM_SHARED_OBJDIR=$(PM_SHARED_SRCDIR)/obj
GAME_SHARED_OBJDIR=$(GAME_SHARED_SRCDIR)/obj

BASE_CFLAGS=	-Dstricmp=strcasecmp -D_strnicmp=strncasecmp -Dstrnicmp=strncasecmp \
		-DCLIENT_WEAPONS -DNULL=0

#safe optimization
CFLAGS=$(BASE_CFLAGS) -w -march=i486

#full optimization
#CFLAGS=$(BASE_CFLAGS) -w -O2 -march=i686 -ffast-math -funroll-loops \
#	-fomit-frame-pointer -fexpensive-optimizations -finline-functions \
#	-malign-loops=2 -malign-jumps=2 -malign-functions=2

#use these when debugging 
#CFLAGS=$(BASE_CFLAGS) -g -w

INCLUDEDIRS=-I. -I$(ENGINE_SRCDIR) -I$(COMMON_SRCDIR) -I$(PM_SHARED_SRCDIR) -I$(GAME_SHARED_SRCDIR)

LDFLAGS=

SHLIBEXT=so
SHLIBCFLAGS=-fPIC
SHLIBLDFLAGS=-lstdc++ -shared
#-lstdc++ -shared
# -Wl,-u,_ZTVN10__cxxabiv120__si_class_type_infoE

DO_CC=$(CC) $(CFLAGS) $(SHLIBCFLAGS) $(INCLUDEDIRS) -o $@ -c $<

#############################################################################
# SETUP AND BUILD
# GAME
#############################################################################

$(DLL_OBJDIR)/%.o: $(DLL_SRCDIR)/%.cpp
	$(DO_CC)

$(WPN_SHARED_OBJDIR)/%.o: $(WPN_SHARED_SRCDIR)/%.cpp
	$(DO_CC)

$(GAME_SHARED_OBJDIR)/%.o: $(GAME_SHARED_SRCDIR)/%.cpp
	$(DO_CC)

$(PM_SHARED_OBJDIR)/%.o: $(PM_SHARED_SRCDIR)/%.c
	$(DO_CC)

OBJ = \
	$(DLL_OBJDIR)/copyright1.o \
	$(DLL_OBJDIR)/copyright10.o \
	$(DLL_OBJDIR)/copyright11.o \
	$(DLL_OBJDIR)/copyright12.o \
	$(DLL_OBJDIR)/copyright13.o \
	$(DLL_OBJDIR)/copyright14.o \
	$(DLL_OBJDIR)/copyright15.o \
	$(DLL_OBJDIR)/copyright16.o \
	$(DLL_OBJDIR)/copyright17.o \
	$(DLL_OBJDIR)/copyright18.o \
	$(DLL_OBJDIR)/copyright19.o \
	$(DLL_OBJDIR)/copyright2.o \
	$(DLL_OBJDIR)/copyright20.o \
	$(DLL_OBJDIR)/copyright21.o \
	$(DLL_OBJDIR)/copyright22.o \
	$(DLL_OBJDIR)/copyright23.o \
	$(DLL_OBJDIR)/copyright24.o \
	$(DLL_OBJDIR)/copyright25.o \
	$(DLL_OBJDIR)/copyright26.o \
	$(DLL_OBJDIR)/copyright27.o \
	$(DLL_OBJDIR)/copyright28.o \
	$(DLL_OBJDIR)/copyright29.o \
	$(DLL_OBJDIR)/copyright3.o \
	$(DLL_OBJDIR)/copyright30.o \
	$(DLL_OBJDIR)/copyright31.o \
	$(DLL_OBJDIR)/copyright32.o \
	$(DLL_OBJDIR)/copyright33.o \
	$(DLL_OBJDIR)/copyright34.o \
	$(DLL_OBJDIR)/copyright35.o \
	$(DLL_OBJDIR)/copyright36.o \
	$(DLL_OBJDIR)/copyright37.o \
	$(DLL_OBJDIR)/copyright38.o \
	$(DLL_OBJDIR)/copyright39.o \
	$(DLL_OBJDIR)/copyright4.o \
	$(DLL_OBJDIR)/copyright40.o \
	$(DLL_OBJDIR)/copyright41.o \
	$(DLL_OBJDIR)/copyright42.o \
	$(DLL_OBJDIR)/copyright43.o \
	$(DLL_OBJDIR)/copyright44.o \
	$(DLL_OBJDIR)/copyright45.o \
	$(DLL_OBJDIR)/copyright46.o \
	$(DLL_OBJDIR)/copyright47.o \
	$(DLL_OBJDIR)/copyright48.o \
	$(DLL_OBJDIR)/copyright49.o \
	$(DLL_OBJDIR)/copyright5.o \
	$(DLL_OBJDIR)/copyright6.o \
	$(DLL_OBJDIR)/copyright7.o \
	$(DLL_OBJDIR)/copyright8.o \
	$(DLL_OBJDIR)/copyright9.o \
	$(DLL_OBJDIR)/airtank.o \
	$(DLL_OBJDIR)/animating.o \
	$(DLL_OBJDIR)/animation.o \
	$(DLL_OBJDIR)/batonsupplice.o \
	$(DLL_OBJDIR)/big_lance.o \
	$(DLL_OBJDIR)/bmodels.o \
	$(DLL_OBJDIR)/buttons.o \
	$(DLL_OBJDIR)/cbase.o \
	$(DLL_OBJDIR)/client.o \
	$(DLL_OBJDIR)/combat.o \
	$(DLL_OBJDIR)/conflict_ents.o \
	$(DLL_OBJDIR)/coujaf.o \
	$(DLL_OBJDIR)/couteau.o \
	$(DLL_OBJDIR)/defaultai.o \
	$(DLL_OBJDIR)/deserteagle.o \
	$(DLL_OBJDIR)/doors.o \
	$(DLL_OBJDIR)/effects.o \
	$(DLL_OBJDIR)/explode.o \
	$(DLL_OBJDIR)/flashbang.o \
	$(DLL_OBJDIR)/flyingmonster.o \
	$(DLL_OBJDIR)/func_break.o \
	$(DLL_OBJDIR)/func_tank.o \
	$(DLL_OBJDIR)/gacgoa.o \
	$(DLL_OBJDIR)/game.o \
	$(DLL_OBJDIR)/gamerules.o \
	$(DLL_OBJDIR)/genericmonster.o \
	$(DLL_OBJDIR)/ggrenade.o \
	$(DLL_OBJDIR)/globals.o \
	$(DLL_OBJDIR)/goaregen.o \
	$(DLL_OBJDIR)/h_ai.o \
	$(DLL_OBJDIR)/h_battery.o \
	$(DLL_OBJDIR)/h_cycler.o \
	$(DLL_OBJDIR)/h_export.o \
	$(DLL_OBJDIR)/handgrenade.o \
	$(DLL_OBJDIR)/healthkit.o \
	$(DLL_OBJDIR)/invis_weap.o \
	$(DLL_OBJDIR)/items.o \
	$(DLL_OBJDIR)/kamakazi.o \
	$(DLL_OBJDIR)/lance.o \
	$(DLL_OBJDIR)/larve.o \
	$(DLL_OBJDIR)/leech.o \
	$(DLL_OBJDIR)/lights.o \
	$(DLL_OBJDIR)/m16.o \
	$(DLL_OBJDIR)/maindieu.o \
	$(DLL_OBJDIR)/maprules.o \
	$(DLL_OBJDIR)/medic.o \
	$(DLL_OBJDIR)/monstermaker.o \
	$(DLL_OBJDIR)/monsters.o \
	$(DLL_OBJDIR)/monsterstate.o \
	$(DLL_OBJDIR)/mortar.o \
	$(DLL_OBJDIR)/mp5.o \
	$(DLL_OBJDIR)/multiplay_gamerules.o \
	$(DLL_OBJDIR)/mustardgrenade.o \
	$(DLL_OBJDIR)/narcogren.o \
	$(DLL_OBJDIR)/nervegrenade.o \
	$(DLL_OBJDIR)/nodes.o \
	$(DLL_OBJDIR)/observer.o \
	$(DLL_OBJDIR)/p90.o \
	$(DLL_OBJDIR)/pathcorner.o \
	$(DLL_OBJDIR)/plane.o \
	$(DLL_OBJDIR)/plats.o \
	$(DLL_OBJDIR)/player.o \
	$(DLL_OBJDIR)/psg1.o \
	$(DLL_OBJDIR)/rat.o \
	$(DLL_OBJDIR)/rpg.o \
	$(DLL_OBJDIR)/reetou.o \
	$(DLL_OBJDIR)/replic_move.o \
	$(DLL_OBJDIR)/replic_weapon.o \
	$(DLL_OBJDIR)/replicateur.o \
	$(DLL_OBJDIR)/replicator.o \
	$(DLL_OBJDIR)/roach.o \
	$(DLL_OBJDIR)/satchel.o \
	$(DLL_OBJDIR)/schedule.o \
	$(DLL_OBJDIR)/scripted.o \
	$(DLL_OBJDIR)/sgtc_entities.o \
	$(DLL_OBJDIR)/sgtc_replicateurs.o \
	$(DLL_OBJDIR)/shield.o \
	$(DLL_OBJDIR)/shotgun.o \
	$(DLL_OBJDIR)/singleplay_gamerules.o \
	$(DLL_OBJDIR)/skill.o \
	$(DLL_OBJDIR)/smokenade.o \
	$(DLL_OBJDIR)/sound.o \
	$(DLL_OBJDIR)/soundent.o \
	$(DLL_OBJDIR)/spectator.o \
	$(DLL_OBJDIR)/squadmonster.o \
	$(DLL_OBJDIR)/stargate_invisi.o \
	$(DLL_OBJDIR)/stargate_replic.o \
	$(DLL_OBJDIR)/stargate_replicateur.o \
	$(DLL_OBJDIR)/stargate_teamcp.o \
	$(DLL_OBJDIR)/stargate_teamdm.o \
	$(DLL_OBJDIR)/stargate_unas.o \
	$(DLL_OBJDIR)/subs.o \
	$(DLL_OBJDIR)/tac.o \
	$(DLL_OBJDIR)/talkmonster.o \
	$(DLL_OBJDIR)/teamplay_gamerules.o \
	$(DLL_OBJDIR)/tempmonster.o \
	$(DLL_OBJDIR)/token.o \
	$(DLL_OBJDIR)/triggers.o \
	$(DLL_OBJDIR)/tripmine.o \
	$(DLL_OBJDIR)/turret.o \
	$(DLL_OBJDIR)/usas.o \
	$(DLL_OBJDIR)/util.o \
	$(DLL_OBJDIR)/weapons.o \
	$(DLL_OBJDIR)/world.o \
	$(DLL_OBJDIR)/xen.o \
	$(DLL_OBJDIR)/zat.o \
	$(DLL_OBJDIR)/zatarc.o \
	$(DLL_OBJDIR)/zombie.o \
	$(DLL_OBJDIR)/votesys.o \
	$(WPN_SHARED_OBJDIR)/hl_wpn_glock.o \
	$(GAME_SHARED_OBJDIR)/voice_gamemgr.o \
	$(PM_SHARED_OBJDIR)/pm_debug.o \
	$(PM_SHARED_OBJDIR)/pm_math.o \
	$(PM_SHARED_OBJDIR)/pm_shared.o

$(DLLNAME)_$(ARCH).$(SHLIBEXT) : neat $(OBJ)
	$(CC) $(CFLAGS) $(SHLIBLDFLAGS) $(LDFLAGS) -o $@ $(OBJ)

neat:
	-mkdir $(DLL_OBJDIR)
	-mkdir $(WPN_SHARED_OBJDIR)
	-mkdir $(GAME_SHARED_OBJDIR)
	-mkdir $(PM_SHARED_OBJDIR)
clean:
	-rm -f $(OBJ)
	-rm -f $(DLLNAME)_$(ARCH).$(SHLIBEXT)
spotless: clean
	-rm -r $(DLL_OBJDIR)
	-rm -r $(WPN_SHARED_OBJDIR)
	-rm -r $(GAME_SHARED_OBJDIR)
	-rm -r $(PM_SHARED_OBJDIR)

