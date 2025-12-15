#include "config.h"

#ifndef __PLAYER_LOTTERY_H__
#define __PLAYER_LOTTERY_H__

class TreasureConfig
{
private:
	enum 
	{
		MAX_LOT = 100,
		MAX_COST = 10,
	};
private:
	struct LOT
	{
		float prob;
		unsigned int id;
		unsigned int count;
		unsigned int rank;
	};
	
	struct REQ
	{
		unsigned int id;
		unsigned int count;
		unsigned int cost[MAX_COST];
	};
	
private:
	bool enable; //Ligar ~ Desligar
	REQ req;
	LOT lot[MAX_LOT];
public:	
	void Init();
	bool IsEnable() { return enable; }
	bool GetItem(unsigned int & id, unsigned int & count, unsigned int & rank);
	unsigned int GetReqItem() { return req.id; }
	unsigned int GetReqCount() { return req.count; }
	unsigned int GetReqCost( unsigned int open_lots ) { return open_lots < MAX_COST ? req.cost[open_lots] : -1; }
	
	static TreasureConfig * GetInstance()
	{
		if (!instance)
		instance = new TreasureConfig();
		return instance;
	}
	static TreasureConfig * instance;
};

//---------------------------------------------------------------------

class LotteryConfig
{
private:
	enum 
	{
		MAX_AWARD = 10,
		MAX_PROB = 4,
		MAX_RANK = 5,
		MAX_LOT = 60,
	};
private:	
	struct AWARD
	{
		unsigned int id;	
		unsigned int score;
		unsigned int count;	
	};
	
	struct LOT
	{
		float prob;
		unsigned int id;
		unsigned int count;
		unsigned int rank;
	};
private:
	bool enable; //включить выключить
	float prob[MAX_PROB]; //шансы выпадения карт 
	AWARD award[MAX_AWARD]; //награды за очки удачи
	LOT lot[MAX_RANK][MAX_LOT]; //призы за карты учавствующие в лотерее
public:
	void Init();
	bool IsEnable() { return enable; }
	unsigned int GetProb();
	bool GetAward( unsigned int score, unsigned int & level, unsigned int & item, unsigned int & count );
	bool GetLot( unsigned int i, unsigned int & id, unsigned int & count, unsigned int & rank );

	static LotteryConfig * GetInstance()
	{
		if (!instance)
		instance = new LotteryConfig();
		return instance;
	}
	static LotteryConfig * instance;
};

//---------------------------------------------------------------------

class gplayer_lottery
{
public:
	enum 
	{
		MAX_LOT = 5,
		MAX_RANK = 5,
		
		BLUE_LOT = 0,
		WHITE_LOT = 1,
		VIO_LOT = 2,
		GOLT_LOT = 3,
		RED_LOT = 4,
		
		COOLDOWN_IDX = 7140,
		COOLDOWN_TIME = 500,
	};
private:
	struct LOT
	{
		unsigned int id; // Ид итема // 0 не открытый
		unsigned int rank_item; //open 0 - серый , 1 - синий , 2 фиол , 3 голд , 4 оранж , 5 ред 
		unsigned int rank_lot; //close 1 - серый , 0 - синий
		unsigned int is_open; // 0 закрытый , 1 открытый 
		unsigned int count;
	};
private:
	unsigned int level;	//уровень удачи, для проверки на выдачу награды
	unsigned int manager; //2 номер менеджера 1 - сундуки, 2 карты
	unsigned int score; //колличество очков
	unsigned int count; // количество итемов
	LOT lot[MAX_LOT]; //карты лотереи
public:	
	bool Init();
	bool AddLot(unsigned int rank_lot, unsigned int pos);
	bool StartX1();
	bool StartX5();
	void OpenLot(unsigned int i, unsigned int & item_id, unsigned int & item_count);
	bool IsStart();
	void GetInfo(unsigned int & manager, unsigned int & score, unsigned int & count, void * buf);
	unsigned int GetLotCount();
	unsigned int GetLotRank(unsigned int i);
	unsigned int GetLevel() { return level; }
	void SetLevel(unsigned int v) { level = v; }
	unsigned int GetScore() { return score; }
	void SetScore(unsigned int v) { score = v; }
};

//---------------------------------------------------------------------

class gplayer_treasure
{
public:
	enum 
	{
		MAX_LOT = 10,
		
		COOLDOWN_IDX = 7141,
		COOLDOWN_TIME = 500,
	};
private:
	struct LOT
	{
		unsigned int id; // ид итема
		unsigned int count; // колличество итемов
		unsigned int box; // номер сундучка слева
		unsigned int lot; // номер сундучка справа
		unsigned int rank; // ранг итема ( используется клиентом ) 
		unsigned int is_open; // открыт ли сундук
	};
private:
	unsigned char manager; //менеджер ( 0 просто информация , 1 поиск сокровищь начался , 2 - сокровище открыто
	unsigned int score; //очки удачи
	unsigned int free_count; // бесплатные попытки 
	unsigned int lot_count; // количество закрытых лотов
	unsigned int box_count; // количество открытых лотов
	unsigned int num_open; // маска очереди открытого предмета
	LOT lot[MAX_LOT];
public:		
	void Init();
	void InitLot(unsigned int _free_count);
	void RebuildLot();
	void OpenLot(unsigned int param, unsigned int & item_id, unsigned int & item_count);
	void GetInfo(unsigned char & _manager, unsigned int & _score, unsigned int & _reserve, unsigned int & _lot_count, unsigned int & _box_count, void * __lot, void * __box);
	unsigned int GetOpenLotCount() { return box_count; }
	unsigned int GetManager() { return manager; }
	void SetManager( unsigned char mgr ) { manager = mgr; }
	unsigned int GetScore() { return score; }
	void SetScore( unsigned int v ) { score = v; }
	unsigned int GetFreeCount() { return free_count; }
};

//---------------------------------------------------------------------

class gplayer_lottery_items
{
public:
	enum 
	{
		MAX_LOT = MAX_SLOT_LOTERY_STORAGE
	};
private:	
	struct ITEM
	{
		unsigned int id;
		unsigned int count;
	};
private:	
	unsigned int count;
	ITEM item[MAX_LOT];
public:	
	void Init();
	unsigned int Rebuild();
	unsigned int Add(unsigned int id , unsigned int count);
	unsigned int Del(unsigned int id);
	unsigned int GetCleanSlot();
	unsigned int GetCountItems();
	void GetInfo( unsigned int & cnt , void * buf );
	
};

//---------------------------------------------------------------------





#endif