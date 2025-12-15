#ifndef __ONLINEGAME_GS_PLAYER_LUA_H__
#define __ONLINEGAME_GS_PLAYER_LUA_H__

#include <uchar.h>
#include <db_if.h>
#include <gsp_if.h>

#include "luamanager.h"

class gplayer_lua
{
public:
	enum 
	{
		MAX_STORAGE_COUNT = 32,
	};

public:

#pragma pack(push, 4)
	struct LUA_ROLE
	{
		float storage[MAX_STORAGE_COUNT];
	};

	struct LUA_USER
	{
		float storage[MAX_STORAGE_COUNT];
	};
#pragma pack(pop)
	int roleid;
	LUA_ROLE _lua_role;
	LUA_USER _lua_user;

public:
	
	void Init();
	void EnterRole(int rid);
	void LoadRole(int rid, void * iData, unsigned int iSize);
	void SaveRole();

	inline double GetLuaStorage(int pos) {	return _lua_role.storage[pos]; }
	inline void SetLuaStorage(int pos, double value) { _lua_role.storage[pos] = value; }
	inline double GetLuaUserStorage(int pos) {	return _lua_user.storage[pos]; }
	inline void SetLuaUserStorage(int pos, double value) { _lua_user.storage[pos] = value; }
	
	inline LUA_ROLE * GetRole() { return &_lua_role; }
	inline LUA_USER * GetUser() { return &_lua_user; }	
	
};







#endif