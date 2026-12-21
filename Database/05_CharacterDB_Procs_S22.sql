/* ============================================================================
   MU Online Season 22 Part 1-1 (IGC Server Suite)
   05_CharacterDB_Procs_S22.sql - Stored Procedures Season 22 (CharacterDB)
   Aplicar em: [MuOnline] e [BattleCore]
   Total de procedures neste arquivo: 118
   Target: SQL Server 2012+ (idempotente)
   ============================================================================ */

SET NOCOUNT ON;
GO

IF OBJECT_ID(N'dbo.IGC_ArcaBattleAllJoinUserSelect', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_ArcaBattleAllJoinUserSelect];
GO
CREATE PROCEDURE dbo.[IGC_ArcaBattleAllJoinUserSelect]
AS
BEGIN
    SET NOCOUNT ON;
    SELECT TOP 0 CAST('' AS VARCHAR(64)) AS [G_Name], CAST(0 AS INT) AS [Number], CAST('' AS VARCHAR(64)) AS [CharName];
END
GO

IF OBJECT_ID(N'dbo.IGC_ArcaBattleAllMarkCntSelect', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_ArcaBattleAllMarkCntSelect];
GO
CREATE PROCEDURE dbo.[IGC_ArcaBattleAllMarkCntSelect]
AS
BEGIN
    SET NOCOUNT ON;
    SELECT TOP 0 CAST('' AS VARCHAR(64)) AS [G_Name], CAST(0 AS INT) AS [MarkCnt];
END
GO

IF OBJECT_ID(N'dbo.IGC_ArcaBattleGuildInsert', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_ArcaBattleGuildInsert];
GO
CREATE PROCEDURE dbo.[IGC_ArcaBattleGuildInsert]
    @p1 VARCHAR(128) = NULL,
    @p2 VARCHAR(128) = NULL,
    @p3 INT = NULL
AS
BEGIN
    SET NOCOUNT ON;
    SELECT CAST(0 AS INT) AS Result;
END
GO

IF OBJECT_ID(N'dbo.IGC_ArcaBattleGuildMarkInfoAllDel', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_ArcaBattleGuildMarkInfoAllDel];
GO
CREATE PROCEDURE dbo.[IGC_ArcaBattleGuildMarkInfoAllDel]
AS
BEGIN
    SET NOCOUNT ON;
    RETURN 0;
END
GO

IF OBJECT_ID(N'dbo.IGC_ArcaBattleGuildMemberInsert', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_ArcaBattleGuildMemberInsert];
GO
CREATE PROCEDURE dbo.[IGC_ArcaBattleGuildMemberInsert]
    @p1 VARCHAR(128) = NULL,
    @p2 VARCHAR(128) = NULL,
    @p3 INT = NULL
AS
BEGIN
    SET NOCOUNT ON;
    SELECT CAST(0 AS INT) AS Result;
END
GO

IF OBJECT_ID(N'dbo.IGC_ArcaBattleGuildMemberSelect', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_ArcaBattleGuildMemberSelect];
GO
CREATE PROCEDURE dbo.[IGC_ArcaBattleGuildMemberSelect]
    @p1 INT = NULL
AS
BEGIN
    SET NOCOUNT ON;
    SELECT TOP 0 CAST(0 AS INT) AS Result;
END
GO

IF OBJECT_ID(N'dbo.IGC_ArcaBattleGuildNamesSelect', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_ArcaBattleGuildNamesSelect];
GO
CREATE PROCEDURE dbo.[IGC_ArcaBattleGuildNamesSelect]
AS
BEGIN
    SET NOCOUNT ON;
    SELECT TOP 0 CAST('' AS VARCHAR(64)) AS [G_Name];
END
GO

IF OBJECT_ID(N'dbo.IGC_ArcaBattleInfoDelete', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_ArcaBattleInfoDelete];
GO
CREATE PROCEDURE dbo.[IGC_ArcaBattleInfoDelete]
AS
BEGIN
    SET NOCOUNT ON;
    RETURN 0;
END
GO

IF OBJECT_ID(N'dbo.IGC_ArcaBattleMarkCntSelect', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_ArcaBattleMarkCntSelect];
GO
CREATE PROCEDURE dbo.[IGC_ArcaBattleMarkCntSelect]
    @p1 INT = NULL
AS
BEGIN
    SET NOCOUNT ON;
    SELECT CAST(0 AS INT) AS Result;
END
GO

IF OBJECT_ID(N'dbo.IGC_ArcaBattleMarkInsert', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_ArcaBattleMarkInsert];
GO
CREATE PROCEDURE dbo.[IGC_ArcaBattleMarkInsert]
    @p1 VARCHAR(128) = NULL,
    @p2 INT = NULL,
    @p3 VARCHAR(128) = NULL,
    @p4 BIGINT = NULL
AS
BEGIN
    SET NOCOUNT ON;
    RETURN 0;
END
GO

IF OBJECT_ID(N'dbo.IGC_ArcaBattleMarkRankSelect', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_ArcaBattleMarkRankSelect];
GO
CREATE PROCEDURE dbo.[IGC_ArcaBattleMarkRankSelect]
    @p1 INT = NULL
AS
BEGIN
    SET NOCOUNT ON;
    SELECT CAST(0 AS INT) AS Result;
END
GO

IF OBJECT_ID(N'dbo.IGC_ArcaBattleMarkRegDel', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_ArcaBattleMarkRegDel];
GO
CREATE PROCEDURE dbo.[IGC_ArcaBattleMarkRegDel]
    @p1 INT = NULL
AS
BEGIN
    SET NOCOUNT ON;
    RETURN 0;
END
GO

IF OBJECT_ID(N'dbo.IGC_ArcaBattleMemberSelect', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_ArcaBattleMemberSelect];
GO
CREATE PROCEDURE dbo.[IGC_ArcaBattleMemberSelect]
    @p1 VARCHAR(128) = NULL
AS
BEGIN
    SET NOCOUNT ON;
    SELECT TOP 0 CAST(0 AS INT) AS Result;
END
GO

IF OBJECT_ID(N'dbo.IGC_ArcaBattleMemberUnderSelect', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_ArcaBattleMemberUnderSelect];
GO
CREATE PROCEDURE dbo.[IGC_ArcaBattleMemberUnderSelect]
    @p1 VARCHAR(128) = NULL
AS
BEGIN
    SET NOCOUNT ON;
    SELECT CAST(0 AS INT) AS Result;
END
GO

IF OBJECT_ID(N'dbo.IGC_ArcaBattleMinGuildDelete', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_ArcaBattleMinGuildDelete];
GO
CREATE PROCEDURE dbo.[IGC_ArcaBattleMinGuildDelete]
    @p1 VARCHAR(128) = NULL
AS
BEGIN
    SET NOCOUNT ON;
    RETURN 0;
END
GO

IF OBJECT_ID(N'dbo.IGC_ArcaBattleMinGuildSelect', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_ArcaBattleMinGuildSelect];
GO
CREATE PROCEDURE dbo.[IGC_ArcaBattleMinGuildSelect]
    @p1 VARCHAR(128) = NULL,
    @p2 INT = NULL
AS
BEGIN
    SET NOCOUNT ON;
    SELECT CAST(0 AS INT) AS Result;
END
GO

IF OBJECT_ID(N'dbo.IGC_ArcaBattleProcInsert', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_ArcaBattleProcInsert];
GO
CREATE PROCEDURE dbo.[IGC_ArcaBattleProcInsert]
    @p1 INT = NULL
AS
BEGIN
    SET NOCOUNT ON;
    RETURN 0;
END
GO

IF OBJECT_ID(N'dbo.IGC_ArcaBattleProcSelect', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_ArcaBattleProcSelect];
GO
CREATE PROCEDURE dbo.[IGC_ArcaBattleProcSelect]
AS
BEGIN
    SET NOCOUNT ON;
    SELECT CAST(0 AS INT) AS Result;
END
GO

IF OBJECT_ID(N'dbo.IGC_ArcaBattleTopRankSelect', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_ArcaBattleTopRankSelect];
GO
CREATE PROCEDURE dbo.[IGC_ArcaBattleTopRankSelect]
AS
BEGIN
    SET NOCOUNT ON;
    SELECT TOP 0 CAST('' AS VARCHAR(64)) AS [G_Name], CAST(0 AS INT) AS [MarkCnt];
END
GO

IF OBJECT_ID(N'dbo.IGC_ArcaBattleWinGuildInsert', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_ArcaBattleWinGuildInsert];
GO
CREATE PROCEDURE dbo.[IGC_ArcaBattleWinGuildInsert]
    @p1 VARCHAR(128) = NULL,
    @p2 INT = NULL,
    @p3 INT = NULL,
    @p4 INT = NULL,
    @p5 BIGINT = NULL
AS
BEGIN
    SET NOCOUNT ON;
    RETURN 0;
END
GO

IF OBJECT_ID(N'dbo.IGC_ArcaBattleWinGuildSelect', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_ArcaBattleWinGuildSelect];
GO
CREATE PROCEDURE dbo.[IGC_ArcaBattleWinGuildSelect]
AS
BEGIN
    SET NOCOUNT ON;
    SELECT TOP 0 CAST('' AS VARCHAR(64)) AS [G_Name], CAST(0 AS INT) AS [G_Number], CAST(0 AS INT) AS [OuccupyObelisk], CAST(0 AS INT) AS [ObeliskGroup];
END
GO

IF OBJECT_ID(N'dbo.IGC_ArtifactUpdate', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_ArtifactUpdate];
GO
CREATE PROCEDURE dbo.[IGC_ArtifactUpdate]
    @p1 VARCHAR(128) = NULL,
    @p2 INT = NULL,
    @p3 BIGINT = NULL,
    @p4 INT = NULL,
    @p5 INT = NULL,
    @p6 INT = NULL,
    @p7 INT = NULL,
    @p8 INT = NULL,
    @p9 INT = NULL,
    @p10 INT = NULL,
    @p11 INT = NULL,
    @p12 INT = NULL,
    @p13 INT = NULL,
    @p14 INT = NULL
AS
BEGIN
    SET NOCOUNT ON;
    RETURN 0;
END
GO

IF OBJECT_ID(N'dbo.IGC_BlessingBoxAddUser', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_BlessingBoxAddUser];
GO
CREATE PROCEDURE dbo.[IGC_BlessingBoxAddUser]
    @p1 VARCHAR(128) = NULL,
    @p2 INT = NULL
AS
BEGIN
    SET NOCOUNT ON;
    RETURN 0;
END
GO

IF OBJECT_ID(N'dbo.IGC_BlessingBoxGetUser', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_BlessingBoxGetUser];
GO
CREATE PROCEDURE dbo.[IGC_BlessingBoxGetUser]
    @p1 VARCHAR(128) = NULL
AS
BEGIN
    SET NOCOUNT ON;
    RETURN 0;
END
GO

IF OBJECT_ID(N'dbo.IGC_BlessingBoxIncSpread', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_BlessingBoxIncSpread];
GO
CREATE PROCEDURE dbo.[IGC_BlessingBoxIncSpread]
    @p1 VARCHAR(128) = NULL
AS
BEGIN
    SET NOCOUNT ON;
    RETURN 0;
END
GO

IF OBJECT_ID(N'dbo.IGC_BlessingBoxLoadRegen', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_BlessingBoxLoadRegen];
GO
CREATE PROCEDURE dbo.[IGC_BlessingBoxLoadRegen]
    @p1 INT = NULL
AS
BEGIN
    SET NOCOUNT ON;
    SELECT CAST(0 AS INT) AS [RegenMonster];
END
GO

IF OBJECT_ID(N'dbo.IGC_BlessingBoxSaveRegen', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_BlessingBoxSaveRegen];
GO
CREATE PROCEDURE dbo.[IGC_BlessingBoxSaveRegen]
    @p1 INT = NULL,
    @p2 INT = NULL
AS
BEGIN
    SET NOCOUNT ON;
    RETURN 0;
END
GO

IF OBJECT_ID(N'dbo.IGC_ChaosCastleFinal_GetPermission', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_ChaosCastleFinal_GetPermission];
GO
CREATE PROCEDURE dbo.[IGC_ChaosCastleFinal_GetPermission]
    @p1 VARCHAR(128) = NULL,
    @p2 INT = NULL
AS
BEGIN
    SET NOCOUNT ON;
    SELECT CAST(0 AS INT) AS Result;
END
GO

IF OBJECT_ID(N'dbo.IGC_ChaosCastleFinal_GetRank', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_ChaosCastleFinal_GetRank];
GO
CREATE PROCEDURE dbo.[IGC_ChaosCastleFinal_GetRank]
    @p1 INT = NULL
AS
BEGIN
    SET NOCOUNT ON;
    SELECT TOP 0 CAST(0 AS INT) AS [mRank], CAST('' AS VARCHAR(64)) AS [mName], CAST(0 AS INT) AS [mPoint];
END
GO

IF OBJECT_ID(N'dbo.IGC_ChaosCastleFinal_Renew', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_ChaosCastleFinal_Renew];
GO
CREATE PROCEDURE dbo.[IGC_ChaosCastleFinal_Renew]
    @p1 INT = NULL
AS
BEGIN
    SET NOCOUNT ON;
    RETURN 0;
END
GO

IF OBJECT_ID(N'dbo.IGC_ChaosCastleFinal_Save', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_ChaosCastleFinal_Save];
GO
CREATE PROCEDURE dbo.[IGC_ChaosCastleFinal_Save]
    @p1 VARCHAR(128) = NULL,
    @p2 INT = NULL,
    @p3 INT = NULL,
    @p4 INT = NULL,
    @p5 BIGINT = NULL,
    @p6 INT = NULL
AS
BEGIN
    SET NOCOUNT ON;
    RETURN 0;
END
GO

IF OBJECT_ID(N'dbo.IGC_CharacterItemDropLoad', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_CharacterItemDropLoad];
GO
CREATE PROCEDURE dbo.[IGC_CharacterItemDropLoad]
    @p1 INT = NULL
AS
BEGIN
    SET NOCOUNT ON;
    SELECT CAST(0 AS INT) AS [item_drop_id], CAST(0 AS INT) AS [item_drop_count] WHERE 1 = 0;
END
GO

IF OBJECT_ID(N'dbo.IGC_CharacterItemDropReset', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_CharacterItemDropReset];
GO
CREATE PROCEDURE dbo.[IGC_CharacterItemDropReset]
AS
BEGIN
    SET NOCOUNT ON;
    RETURN 0;
END
GO

IF OBJECT_ID(N'dbo.IGC_CharacterItemDropSave', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_CharacterItemDropSave];
GO
CREATE PROCEDURE dbo.[IGC_CharacterItemDropSave]
    @p1 INT = NULL,
    @p2 INT = NULL,
    @p3 INT = NULL
AS
BEGIN
    SET NOCOUNT ON;
    RETURN 0;
END
GO

IF OBJECT_ID(N'dbo.IGC_ClassQuest_MonsterKillLoad', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_ClassQuest_MonsterKillLoad];
GO
CREATE PROCEDURE dbo.[IGC_ClassQuest_MonsterKillLoad]
    @p1 VARCHAR(128) = NULL
AS
BEGIN
    SET NOCOUNT ON;
    SELECT CAST(0 AS INT) AS [QuestIndex], CAST(0 AS INT) AS [MonsterIndex_1], CAST(0 AS INT) AS [MonsterKillCount_1], CAST(0 AS INT) AS [MonsterIndex_2], CAST(0 AS INT) AS [MonsterKillCount_2], CAST(0 AS INT) AS [MonsterIndex_3], CAST(0 AS INT) AS [MonsterKillCount_3], CAST(0 AS INT) AS [MonsterIndex_4], CAST(0 AS INT) AS [MonsterKillCount_4], CAST(0 AS INT) AS [MonsterIndex_5], CAST(0 AS INT) AS [MonsterKillCount_5] WHERE 1 = 0;
END
GO

IF OBJECT_ID(N'dbo.IGC_ClassQuest_MonsterKillSave', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_ClassQuest_MonsterKillSave];
GO
CREATE PROCEDURE dbo.[IGC_ClassQuest_MonsterKillSave]
    @p1 VARCHAR(128) = NULL,
    @p2 INT = NULL,
    @p3 INT = NULL,
    @p4 INT = NULL,
    @p5 INT = NULL,
    @p6 INT = NULL,
    @p7 INT = NULL,
    @p8 INT = NULL,
    @p9 INT = NULL,
    @p10 INT = NULL,
    @p11 INT = NULL,
    @p12 INT = NULL
AS
BEGIN
    SET NOCOUNT ON;
    RETURN 0;
END
GO

IF OBJECT_ID(N'dbo.IGC_DailyRewardCheckCharLevel', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_DailyRewardCheckCharLevel];
GO
CREATE PROCEDURE dbo.[IGC_DailyRewardCheckCharLevel]
    @p1 VARCHAR(128) = NULL,
    @p2 INT = NULL
AS
BEGIN
    SET NOCOUNT ON;
    SELECT CAST(0 AS INT) AS [Result];
END
GO

IF OBJECT_ID(N'dbo.IGC_DevilSquareFinal_CanPartyEnter', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_DevilSquareFinal_CanPartyEnter];
GO
CREATE PROCEDURE dbo.[IGC_DevilSquareFinal_CanPartyEnter]
    @p1 VARCHAR(128) = NULL,
    @p2 VARCHAR(128) = NULL,
    @p3 VARCHAR(128) = NULL,
    @p4 VARCHAR(128) = NULL,
    @p5 INT = NULL
AS
BEGIN
    SET NOCOUNT ON;
    SELECT CAST(0 AS INT) AS [Result], CAST(0 AS INT) AS [EnterCount];
END
GO

IF OBJECT_ID(N'dbo.IGC_DevilSquareFinal_GetRank', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_DevilSquareFinal_GetRank];
GO
CREATE PROCEDURE dbo.[IGC_DevilSquareFinal_GetRank]
    @p1 INT = NULL
AS
BEGIN
    SET NOCOUNT ON;
    SELECT TOP 0 CAST(0 AS INT) AS [mRank], CAST('' AS VARCHAR(64)) AS [mUserName1], CAST('' AS VARCHAR(64)) AS [mUserName2], CAST(0 AS INT) AS [mServerCode1], CAST(0 AS INT) AS [mServerCode2], CAST(0 AS INT) AS [mPoint], CAST(0 AS INT) AS [mYear], CAST(0 AS INT) AS [mMonth], CAST(0 AS INT) AS [mDay];
END
GO

IF OBJECT_ID(N'dbo.IGC_DevilSquareFinal_Renew', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_DevilSquareFinal_Renew];
GO
CREATE PROCEDURE dbo.[IGC_DevilSquareFinal_Renew]
    @p1 INT = NULL
AS
BEGIN
    SET NOCOUNT ON;
    RETURN 0;
END
GO

IF OBJECT_ID(N'dbo.IGC_DevilSquareFinal_Save', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_DevilSquareFinal_Save];
GO
CREATE PROCEDURE dbo.[IGC_DevilSquareFinal_Save]
    @p1 VARCHAR(128) = NULL,
    @p2 VARCHAR(128) = NULL,
    @p3 INT = NULL,
    @p4 VARCHAR(128) = NULL,
    @p5 VARCHAR(128) = NULL,
    @p6 INT = NULL,
    @p7 INT = NULL,
    @p8 INT = NULL,
    @p9 INT = NULL
AS
BEGIN
    SET NOCOUNT ON;
    RETURN 0;
END
GO

IF OBJECT_ID(N'dbo.IGC_EventMapEnterCount_Get', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_EventMapEnterCount_Get];
GO
CREATE PROCEDURE dbo.[IGC_EventMapEnterCount_Get]
    @p1 VARCHAR(128) = NULL
AS
BEGIN
    SET NOCOUNT ON;
    SELECT CAST(0 AS INT) AS [BloodCastle], CAST(0 AS INT) AS [ChaosCastle], CAST(0 AS INT) AS [DevilSquare], CAST(0 AS INT) AS [DoppelGanger], CAST(0 AS INT) AS [ImperialGuardian], CAST(0 AS INT) AS [IllusionTempleRenewal], CAST(0 AS INT) AS [BossBattle], CAST(0 AS INT) AS [Labyrinth];
END
GO

IF OBJECT_ID(N'dbo.IGC_EventMapEnterCount_Set', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_EventMapEnterCount_Set];
GO
CREATE PROCEDURE dbo.[IGC_EventMapEnterCount_Set]
    @p1 VARCHAR(128) = NULL,
    @p2 INT = NULL,
    @p3 INT = NULL,
    @p4 INT = NULL,
    @p5 INT = NULL,
    @p6 INT = NULL,
    @p7 INT = NULL,
    @p8 INT = NULL,
    @p9 INT = NULL
AS
BEGIN
    SET NOCOUNT ON;
    RETURN 0;
END
GO

IF OBJECT_ID(N'dbo.IGC_EvolutionMonsterInfoLoad', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_EvolutionMonsterInfoLoad];
GO
CREATE PROCEDURE dbo.[IGC_EvolutionMonsterInfoLoad]
    @p1 VARCHAR(128) = NULL,
    @p2 VARCHAR(128) = NULL
AS
BEGIN
    SET NOCOUNT ON;
    SELECT CAST(0 AS INT) AS [MonsterIndex1], CAST(0 AS INT) AS [MonsterLevel1], CAST(0 AS INT) AS [KillCount1], CAST(0 AS INT) AS [MonsterIndex2], CAST(0 AS INT) AS [MonsterLevel2], CAST(0 AS INT) AS [KillCount2], CAST(0 AS INT) AS [MonsterIndex3], CAST(0 AS INT) AS [MonsterLevel3], CAST(0 AS INT) AS [KillCount3], CAST(0 AS INT) AS [MonsterIndex4], CAST(0 AS INT) AS [MonsterLevel4], CAST(0 AS INT) AS [KillCount4], CAST(0 AS INT) AS [MonsterIndex5], CAST(0 AS INT) AS [MonsterLevel5], CAST(0 AS INT) AS [KillCount5], CAST(0 AS BIGINT) AS [AccumDmg];
END
GO

IF OBJECT_ID(N'dbo.IGC_EvolutionMonsterInfoSave', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_EvolutionMonsterInfoSave];
GO
CREATE PROCEDURE dbo.[IGC_EvolutionMonsterInfoSave]
    @p1 VARCHAR(128) = NULL,
    @p2 VARCHAR(128) = NULL,
    @p3 INT = NULL,
    @p4 INT = NULL,
    @p5 INT = NULL,
    @p6 INT = NULL,
    @p7 INT = NULL,
    @p8 INT = NULL,
    @p9 INT = NULL,
    @p10 INT = NULL,
    @p11 INT = NULL,
    @p12 INT = NULL,
    @p13 INT = NULL,
    @p14 INT = NULL,
    @p15 INT = NULL,
    @p16 INT = NULL,
    @p17 INT = NULL,
    @p18 BIGINT = NULL
AS
BEGIN
    SET NOCOUNT ON;
    RETURN 0;
END
GO

IF OBJECT_ID(N'dbo.IGC_GetLoadRestoreInventory', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_GetLoadRestoreInventory];
GO
CREATE PROCEDURE dbo.[IGC_GetLoadRestoreInventory]
    @AccountID VARCHAR(10) = NULL,
    @Name      VARCHAR(10) = NULL
AS
BEGIN
    SET NOCOUNT ON;
    DECLARE @Empty VARBINARY(MAX) = CAST(REPLICATE(CAST(0xFF AS VARBINARY(MAX)), 230) AS VARBINARY(MAX));

    IF NOT EXISTS (SELECT 1 FROM dbo.IGC_RestoreInventory WHERE Name = @Name)
    BEGIN
        INSERT INTO dbo.IGC_RestoreInventory (Name, Inventory)
        VALUES (@Name, @Empty);
    END
    ELSE IF EXISTS (SELECT 1 FROM dbo.IGC_RestoreInventory WHERE Name = @Name AND (Inventory IS NULL OR DATALENGTH(Inventory) <> 230))
    BEGIN
        UPDATE dbo.IGC_RestoreInventory
        SET Inventory = @Empty
        WHERE Name = @Name;
    END

    SELECT Inventory AS Data
    FROM dbo.IGC_RestoreInventory
    WHERE Name = @Name;
END
GO

IF OBJECT_ID(N'dbo.IGC_Get_ManualPlayServer_PlayTime', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_Get_ManualPlayServer_PlayTime];
GO
CREATE PROCEDURE dbo.[IGC_Get_ManualPlayServer_PlayTime]
    @p1 VARCHAR(128) = NULL
AS
BEGIN
    SET NOCOUNT ON;
    RETURN 0;
END
GO

IF OBJECT_ID(N'dbo.IGC_HuntingRecordDelete', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_HuntingRecordDelete];
GO
CREATE PROCEDURE dbo.[IGC_HuntingRecordDelete]
    @p1 VARCHAR(128) = NULL,
    @p2 VARCHAR(128) = NULL,
    @p3 INT = NULL,
    @p4 INT = NULL,
    @p5 INT = NULL,
    @p6 INT = NULL
AS
BEGIN
    SET NOCOUNT ON;
    RETURN 0;
END
GO

IF OBJECT_ID(N'dbo.IGC_HuntingRecordDeleteMapAll', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_HuntingRecordDeleteMapAll];
GO
CREATE PROCEDURE dbo.[IGC_HuntingRecordDeleteMapAll]
    @p1 VARCHAR(128) = NULL,
    @p2 VARCHAR(128) = NULL,
    @p3 INT = NULL
AS
BEGIN
    SET NOCOUNT ON;
    RETURN 0;
END
GO

IF OBJECT_ID(N'dbo.IGC_HuntingRecordInfoSave', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_HuntingRecordInfoSave];
GO
CREATE PROCEDURE dbo.[IGC_HuntingRecordInfoSave]
    @p1 VARCHAR(128) = NULL,
    @p2 VARCHAR(128) = NULL,
    @p3 INT = NULL,
    @p4 INT = NULL,
    @p5 INT = NULL,
    @p6 INT = NULL,
    @p7 INT = NULL,
    @p8 INT = NULL,
    @p9 BIGINT = NULL,
    @p10 BIGINT = NULL,
    @p11 INT = NULL,
    @p12 INT = NULL,
    @p13 BIGINT = NULL,
    @p14 BIGINT = NULL,
    @p15 BIGINT = NULL,
    @p16 INT = NULL,
    @p17 INT = NULL,
    @p18 INT = NULL,
    @p19 INT = NULL,
    @p20 INT = NULL,
    @p21 INT = NULL,
    @p22 INT = NULL
AS
BEGIN
    SET NOCOUNT ON;
    RETURN 0;
END
GO

IF OBJECT_ID(N'dbo.IGC_HuntingRecordInfoUserOpenLoad', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_HuntingRecordInfoUserOpenLoad];
GO
CREATE PROCEDURE dbo.[IGC_HuntingRecordInfoUserOpenLoad]
    @p1 VARCHAR(128) = NULL,
    @p2 VARCHAR(128) = NULL
AS
BEGIN
    SET NOCOUNT ON;
    SELECT CAST(0 AS INT) AS [UserOpen];
END
GO

IF OBJECT_ID(N'dbo.IGC_HuntingRecordInfoUserOpenSave', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_HuntingRecordInfoUserOpenSave];
GO
CREATE PROCEDURE dbo.[IGC_HuntingRecordInfoUserOpenSave]
    @p1 VARCHAR(128) = NULL,
    @p2 VARCHAR(128) = NULL,
    @p3 INT = NULL
AS
BEGIN
    SET NOCOUNT ON;
    RETURN 0;
END
GO

IF OBJECT_ID(N'dbo.IGC_HuntingRecordLoad', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_HuntingRecordLoad];
GO
CREATE PROCEDURE dbo.[IGC_HuntingRecordLoad]
    @p1 VARCHAR(128) = NULL,
    @p2 VARCHAR(128) = NULL,
    @p3 INT = NULL
AS
BEGIN
    SET NOCOUNT ON;
    RETURN 0;
END
GO

IF OBJECT_ID(N'dbo.IGC_HuntingRecordLoad_Current', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_HuntingRecordLoad_Current];
GO
CREATE PROCEDURE dbo.[IGC_HuntingRecordLoad_Current]
    @p1 VARCHAR(128) = NULL,
    @p2 VARCHAR(128) = NULL,
    @p3 INT = NULL,
    @p4 INT = NULL,
    @p5 INT = NULL,
    @p6 INT = NULL
AS
BEGIN
    SET NOCOUNT ON;
    RETURN 0;
END
GO

IF OBJECT_ID(N'dbo.IGC_ITL_GetGuildCnt', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_ITL_GetGuildCnt];
GO
CREATE PROCEDURE dbo.[IGC_ITL_GetGuildCnt]
    @p1 VARCHAR(128) = NULL
AS
BEGIN
    SET NOCOUNT ON;
    SELECT CAST(0 AS INT) AS [mEnterCount];
END
GO

IF OBJECT_ID(N'dbo.IGC_ITL_GetGuildRank', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_ITL_GetGuildRank];
GO
CREATE PROCEDURE dbo.[IGC_ITL_GetGuildRank]
AS
BEGIN
    SET NOCOUNT ON;
    RETURN 0;
END
GO

IF OBJECT_ID(N'dbo.IGC_ITL_GetTournament', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_ITL_GetTournament];
GO
CREATE PROCEDURE dbo.[IGC_ITL_GetTournament]
    @p1 INT = NULL
AS
BEGIN
    SET NOCOUNT ON;
    SELECT TOP 0 CAST(0 AS INT) AS [mRank], CAST('' AS VARCHAR(64)) AS [mUserName], CAST('' AS VARCHAR(64)) AS [mGuildName], CAST(0 AS INT) AS [mEnterCount], CAST(0 AS INT) AS [mPoint], CAST(0 AS INT) AS [mGotReward];
END
GO

IF OBJECT_ID(N'dbo.IGC_ITL_GetUserEnterCnt', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_ITL_GetUserEnterCnt];
GO
CREATE PROCEDURE dbo.[IGC_ITL_GetUserEnterCnt]
    @p1 VARCHAR(128) = NULL
AS
BEGIN
    SET NOCOUNT ON;
    RETURN 0;
END
GO

IF OBJECT_ID(N'dbo.IGC_ITL_GetUserRewardList', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_ITL_GetUserRewardList];
GO
CREATE PROCEDURE dbo.[IGC_ITL_GetUserRewardList]
AS
BEGIN
    SET NOCOUNT ON;
    SELECT TOP 0 CAST(0 AS INT) AS [mRank], CAST('' AS VARCHAR(64)) AS [mUserName], CAST('' AS VARCHAR(64)) AS [mGuildName], CAST(0 AS INT) AS [mEnterCount], CAST(0 AS INT) AS [mPoint], CAST(0 AS INT) AS [mGotReward];
END
GO

IF OBJECT_ID(N'dbo.IGC_ITL_GiveReward', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_ITL_GiveReward];
GO
CREATE PROCEDURE dbo.[IGC_ITL_GiveReward]
    @p1 VARCHAR(128) = NULL
AS
BEGIN
    SET NOCOUNT ON;
    SELECT CAST(0 AS INT) AS [mEnterCount];
END
GO

IF OBJECT_ID(N'dbo.IGC_ITL_RenewGuildRank', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_ITL_RenewGuildRank];
GO
CREATE PROCEDURE dbo.[IGC_ITL_RenewGuildRank]
    @p1 INT = NULL
AS
BEGIN
    SET NOCOUNT ON;
    SELECT CAST(0 AS INT) AS [mRank], CAST('' AS VARCHAR(64)) AS [mGuildName], CAST(0 AS INT) AS [mITLType], CAST(0 AS INT) AS [mWin], CAST(0 AS INT) AS [mLose];
END
GO

IF OBJECT_ID(N'dbo.IGC_ITL_UpdateGuildPoint', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_ITL_UpdateGuildPoint];
GO
CREATE PROCEDURE dbo.[IGC_ITL_UpdateGuildPoint]
    @p1 VARCHAR(128) = NULL,
    @p2 INT = NULL,
    @p3 INT = NULL,
    @p4 INT = NULL,
    @p5 INT = NULL,
    @p6 INT = NULL
AS
BEGIN
    SET NOCOUNT ON;
    SELECT CAST(0 AS INT) AS [mRank], CAST('' AS VARCHAR(64)) AS [mGuildName];
END
GO

IF OBJECT_ID(N'dbo.IGC_ITL_UpdateUserPoint', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_ITL_UpdateUserPoint];
GO
CREATE PROCEDURE dbo.[IGC_ITL_UpdateUserPoint]
    @p1 VARCHAR(128) = NULL,
    @p2 VARCHAR(128) = NULL,
    @p3 INT = NULL,
    @p4 INT = NULL,
    @p5 INT = NULL,
    @p6 INT = NULL,
    @p7 INT = NULL,
    @p8 INT = NULL
AS
BEGIN
    SET NOCOUNT ON;
    SELECT CAST(0 AS INT) AS [mRank], CAST('' AS VARCHAR(64)) AS [mGuildName], CAST(0 AS INT) AS [mITLType], CAST(0 AS INT) AS [mWin], CAST(0 AS INT) AS [mLose];
END
GO

IF OBJECT_ID(N'dbo.IGC_ITL_UserRewardRenew', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_ITL_UserRewardRenew];
GO
CREATE PROCEDURE dbo.[IGC_ITL_UserRewardRenew]
AS
BEGIN
    SET NOCOUNT ON;
    SELECT CAST(0 AS INT) AS [mRank], CAST('' AS VARCHAR(64)) AS [mUserName], CAST('' AS VARCHAR(64)) AS [mGuildName], CAST(0 AS INT) AS [mEnterCount], CAST(0 AS INT) AS [mPoint], CAST(0 AS INT) AS [mGotReward];
END
GO

IF OBJECT_ID(N'dbo.IGC_LabyrinthLeagueLogSetSave', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_LabyrinthLeagueLogSetSave];
GO
CREATE PROCEDURE dbo.[IGC_LabyrinthLeagueLogSetSave]
    @p1 VARCHAR(128) = NULL,
    @p2 VARCHAR(128) = NULL,
    @p3 INT = NULL,
    @p4 INT = NULL
AS
BEGIN
    SET NOCOUNT ON;
    RETURN 0;
END
GO

IF OBJECT_ID(N'dbo.IGC_LabyrinthLeagueSavePoint', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_LabyrinthLeagueSavePoint];
GO
CREATE PROCEDURE dbo.[IGC_LabyrinthLeagueSavePoint]
    @p1 VARCHAR(128) = NULL,
    @p2 VARCHAR(128) = NULL,
    @p3 INT = NULL,
    @p4 BIGINT = NULL
AS
BEGIN
    SET NOCOUNT ON;
    RETURN 0;
END
GO

IF OBJECT_ID(N'dbo.IGC_Labyrinth_GetTopLevelGroup', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_Labyrinth_GetTopLevelGroup];
GO
CREATE PROCEDURE dbo.[IGC_Labyrinth_GetTopLevelGroup]
AS
BEGIN
    SET NOCOUNT ON;
    SELECT CAST(0 AS INT) AS [TopLevelGroup];
END
GO

IF OBJECT_ID(N'dbo.IGC_Labyrinth_LeagueAddUser', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_Labyrinth_LeagueAddUser];
GO
CREATE PROCEDURE dbo.[IGC_Labyrinth_LeagueAddUser]
    @p1 VARCHAR(128) = NULL,
    @p2 VARCHAR(128) = NULL,
    @p3 INT = NULL,
    @p4 INT = NULL
AS
BEGIN
    SET NOCOUNT ON;
    RETURN 0;
END
GO

IF OBJECT_ID(N'dbo.IGC_Labyrinth_LoadUserInfo', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_Labyrinth_LoadUserInfo];
GO
CREATE PROCEDURE dbo.[IGC_Labyrinth_LoadUserInfo]
    @p1 VARCHAR(128) = NULL,
    @p2 VARCHAR(128) = NULL
AS
BEGIN
    SET NOCOUNT ON;
    SELECT CAST(0 AS INT) AS [Result], CAST(0 AS INT) AS [Point], CAST(0 AS INT) AS [TodayClear];
END
GO

IF OBJECT_ID(N'dbo.IGC_Labyrinth_LoadUserLeagueData', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_Labyrinth_LoadUserLeagueData];
GO
CREATE PROCEDURE dbo.[IGC_Labyrinth_LoadUserLeagueData]
    @p1 VARCHAR(128) = NULL,
    @p2 VARCHAR(128) = NULL,
    @p3 INT = NULL
AS
BEGIN
    SET NOCOUNT ON;
    SELECT CAST(0 AS INT) AS [Class], CAST(0 AS INT) AS [Point], CAST('' AS VARCHAR(64)) AS [Name], CAST(0 AS INT) AS [GroupNum], CAST(0 AS INT) AS [GroupLevel];
END
GO

IF OBJECT_ID(N'dbo.IGC_LoadAutoStat', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_LoadAutoStat];
GO
CREATE PROCEDURE dbo.[IGC_LoadAutoStat]
    @p1 INT = NULL
AS
BEGIN
    SET NOCOUNT ON;
    SELECT CAST(0 AS INT) AS [enabled], CAST(0 AS INT) AS [percentage], CAST(0 AS INT) AS [stop_at_target], CAST(0 AS INT) AS [free_points_min], CAST(0 AS INT) AS [strength_val], CAST(0 AS INT) AS [dexterity_val], CAST(0 AS INT) AS [vitality_val], CAST(0 AS INT) AS [energy_val], CAST(0 AS INT) AS [command_val], CAST(0 AS INT) AS [strength_target], CAST(0 AS INT) AS [dexterity_target], CAST(0 AS INT) AS [vitality_target], CAST(0 AS INT) AS [energy_target], CAST(0 AS INT) AS [command_target];
END
GO

IF OBJECT_ID(N'dbo.IGC_LoadGuideQuestInfo', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_LoadGuideQuestInfo];
GO
CREATE PROCEDURE dbo.[IGC_LoadGuideQuestInfo]
    @p1 INT = NULL
AS
BEGIN
    SET NOCOUNT ON;
    SELECT CAST(0 AS INT) AS [quest_id], CAST(0 AS INT) AS [count], CAST(0 AS INT) AS [state], CAST(0 AS BIGINT) AS [date] WHERE 1 = 0;
END
GO

IF OBJECT_ID(N'dbo.IGC_LoadItemBankInfo', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_LoadItemBankInfo];
GO
CREATE PROCEDURE dbo.[IGC_LoadItemBankInfo]
    @p1 INT = NULL
AS
BEGIN
    SET NOCOUNT ON;
    SELECT CAST(0 AS INT) AS [bank_type], CAST(0 AS INT) AS [bank_level], CAST(0 AS INT) AS [cur_item_count] WHERE 1 = 0;
END
GO

IF OBJECT_ID(N'dbo.IGC_LoadMonsterKillCountData', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_LoadMonsterKillCountData];
GO
CREATE PROCEDURE dbo.[IGC_LoadMonsterKillCountData]
    @p1 INT = NULL
AS
BEGIN
    SET NOCOUNT ON;
    SELECT CAST(0 AS INT) AS [monster_id], CAST(0 AS INT) AS [kill_count] WHERE 1 = 0;
END
GO

IF OBJECT_ID(N'dbo.IGC_LoadMuQuestInfo', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_LoadMuQuestInfo];
GO
CREATE PROCEDURE dbo.[IGC_LoadMuQuestInfo]
    @p1 INT = NULL
AS
BEGIN
    SET NOCOUNT ON;
    SELECT CAST(0 AS INT) AS [quest_id], CAST(0 AS INT) AS [state], CAST(0 AS INT) AS [objective], CAST(0 AS BIGINT) AS [date] WHERE 1 = 0;
END
GO

IF OBJECT_ID(N'dbo.IGC_MonsterSoulConverterGainInfoSet', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_MonsterSoulConverterGainInfoSet];
GO
CREATE PROCEDURE dbo.[IGC_MonsterSoulConverterGainInfoSet]
    @p1 VARCHAR(128) = NULL,
    @p2 INT = NULL,
    @p3 BIGINT = NULL,
    @p4 INT = NULL,
    @p5 INT = NULL,
    @p6 INT = NULL,
    @p7 INT = NULL,
    @p8 INT = NULL,
    @p9 INT = NULL,
    @p10 INT = NULL,
    @p11 INT = NULL,
    @p12 INT = NULL
AS
BEGIN
    SET NOCOUNT ON;
    RETURN 0;
END
GO

IF OBJECT_ID(N'dbo.IGC_MonsterSoulConverterInsert', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_MonsterSoulConverterInsert];
GO
CREATE PROCEDURE dbo.[IGC_MonsterSoulConverterInsert]
    @p1 VARCHAR(128) = NULL,
    @p2 INT = NULL,
    @p3 INT = NULL,
    @p4 BIGINT = NULL,
    @p5 INT = NULL,
    @p6 BIGINT = NULL,
    @p7 INT = NULL,
    @p8 INT = NULL,
    @p9 INT = NULL,
    @p10 INT = NULL,
    @p11 INT = NULL,
    @p12 INT = NULL,
    @p13 INT = NULL,
    @p14 INT = NULL,
    @p15 INT = NULL
AS
BEGIN
    SET NOCOUNT ON;
    RETURN 0;
END
GO

IF OBJECT_ID(N'dbo.IGC_MonsterSoulConverterSelect', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_MonsterSoulConverterSelect];
GO
CREATE PROCEDURE dbo.[IGC_MonsterSoulConverterSelect]
    @p1 VARCHAR(128) = NULL
AS
BEGIN
    SET NOCOUNT ON;
    SELECT CAST(0 AS INT) AS [ItemCode], CAST(0 AS INT) AS [ItemStatus], CAST(0 AS BIGINT) AS [SerialCode], CAST(0 AS INT) AS [ConverterLevel], CAST(0 AS INT) AS [ExpireDateConvert], CAST(0 AS INT) AS [GainType1], CAST(0 AS INT) AS [GainCount1], CAST(0 AS INT) AS [GainType2], CAST(0 AS INT) AS [GainCount2], CAST(0 AS INT) AS [GainType3], CAST(0 AS INT) AS [GainCount3], CAST(0 AS INT) AS [GainType4], CAST(0 AS INT) AS [GainCount4] WHERE 1 = 0;
END
GO

IF OBJECT_ID(N'dbo.IGC_MonsterSoulConverterUpdate', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_MonsterSoulConverterUpdate];
GO
CREATE PROCEDURE dbo.[IGC_MonsterSoulConverterUpdate]
    @p1 VARCHAR(128) = NULL,
    @p2 INT = NULL,
    @p3 BIGINT = NULL,
    @p4 INT = NULL,
    @p5 INT = NULL
AS
BEGIN
    SET NOCOUNT ON;
    RETURN 0;
END
GO

IF OBJECT_ID(N'dbo.IGC_MonsterSoulPurchasesSelect', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_MonsterSoulPurchasesSelect];
GO
CREATE PROCEDURE dbo.[IGC_MonsterSoulPurchasesSelect]
    @p1 VARCHAR(128) = NULL
AS
BEGIN
    SET NOCOUNT ON;
    SELECT CAST(0 AS INT) AS [AvailablePurchases];
END
GO

IF OBJECT_ID(N'dbo.IGC_MonsterSoulPurchasesUpdate', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_MonsterSoulPurchasesUpdate];
GO
CREATE PROCEDURE dbo.[IGC_MonsterSoulPurchasesUpdate]
    @p1 VARCHAR(128) = NULL,
    @p2 INT = NULL
AS
BEGIN
    SET NOCOUNT ON;
    RETURN 0;
END
GO

IF OBJECT_ID(N'dbo.IGC_MuunConditionInfoDel', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_MuunConditionInfoDel];
GO
CREATE PROCEDURE dbo.[IGC_MuunConditionInfoDel]
    @p1 VARCHAR(128) = NULL
AS
BEGIN
    SET NOCOUNT ON;
    RETURN 0;
END
GO

IF OBJECT_ID(N'dbo.IGC_MuunConditionInfoGetLoad', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_MuunConditionInfoGetLoad];
GO
CREATE PROCEDURE dbo.[IGC_MuunConditionInfoGetLoad]
    @p1 VARCHAR(128) = NULL
AS
BEGIN
    SET NOCOUNT ON;
    SELECT CAST(0 AS INT) AS [SlotIndex], CAST(0 AS INT) AS [ConditionType], CAST(0 AS INT) AS [Value] WHERE 1 = 0;
END
GO

IF OBJECT_ID(N'dbo.IGC_MuunConditionInfoSetSave', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_MuunConditionInfoSetSave];
GO
CREATE PROCEDURE dbo.[IGC_MuunConditionInfoSetSave]
    @p1 VARCHAR(128) = NULL,
    @p2 INT = NULL,
    @p3 INT = NULL,
    @p4 INT = NULL
AS
BEGIN
    SET NOCOUNT ON;
    RETURN 0;
END
GO

IF OBJECT_ID(N'dbo.IGC_MuunPeriodInsert', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_MuunPeriodInsert];
GO
CREATE PROCEDURE dbo.[IGC_MuunPeriodInsert]
    @p1 VARCHAR(128) = NULL,
    @p2 INT = NULL,
    @p3 BIGINT = NULL,
    @p4 INT = NULL,
    @p5 BIGINT = NULL
AS
BEGIN
    SET NOCOUNT ON;
    RETURN 0;
END
GO

IF OBJECT_ID(N'dbo.IGC_MuunPeriodSelect', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_MuunPeriodSelect];
GO
CREATE PROCEDURE dbo.[IGC_MuunPeriodSelect]
    @p1 VARCHAR(128) = NULL
AS
BEGIN
    SET NOCOUNT ON;
    SELECT CAST(0 AS INT) AS [ItemType], CAST(0 AS BIGINT) AS [Serial], CAST(0 AS BIGINT) AS [ExpireDateConvert] WHERE 1 = 0;
END
GO

IF OBJECT_ID(N'dbo.IGC_MuunPeriodUpdate', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_MuunPeriodUpdate];
GO
CREATE PROCEDURE dbo.[IGC_MuunPeriodUpdate]
    @p1 VARCHAR(128) = NULL,
    @p2 INT = NULL,
    @p3 BIGINT = NULL,
    @p4 INT = NULL
AS
BEGIN
    SET NOCOUNT ON;
    RETURN 0;
END
GO

IF OBJECT_ID(N'dbo.IGC_PentagramInfoDelete', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_PentagramInfoDelete];
GO
CREATE PROCEDURE dbo.[IGC_PentagramInfoDelete]
    @p1 INT = NULL,
    @p2 VARCHAR(128) = NULL,
    @p3 VARCHAR(128) = NULL,
    @p4 INT = NULL,
    @p5 INT = NULL
AS
BEGIN
    SET NOCOUNT ON;
    RETURN 0;
END
GO

IF OBJECT_ID(N'dbo.IGC_PentagramInfoSelect', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_PentagramInfoSelect];
GO
CREATE PROCEDURE dbo.[IGC_PentagramInfoSelect]
    @p1 INT = NULL,
    @p2 VARCHAR(128) = NULL,
    @p3 VARCHAR(128) = NULL,
    @p4 INT = NULL
AS
BEGIN
    SET NOCOUNT ON;
    SELECT CAST(0 AS INT) AS [JewelIndex], CAST(0 AS INT) AS [ItemType], CAST(0 AS INT) AS [ItemIndex], CAST(0 AS INT) AS [MainAttribute], CAST(0 AS INT) AS [JewelLevel], CAST(0 AS INT) AS [Rank1], CAST(0 AS INT) AS [Rank1Level], CAST(0 AS INT) AS [Rank2], CAST(0 AS INT) AS [Rank2Level], CAST(0 AS INT) AS [Rank3], CAST(0 AS INT) AS [Rank3Level], CAST(0 AS INT) AS [Rank4], CAST(0 AS INT) AS [Rank4Level], CAST(0 AS INT) AS [Rank5], CAST(0 AS INT) AS [Rank5Level], CAST(0 AS INT) AS [SetOption] WHERE 1 = 0;
END
GO

IF OBJECT_ID(N'dbo.IGC_PentagramInfoSelectOne', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_PentagramInfoSelectOne];
GO
CREATE PROCEDURE dbo.[IGC_PentagramInfoSelectOne]
    @p1 VARCHAR(128) = NULL,
    @p2 VARCHAR(128) = NULL,
    @p3 INT = NULL,
    @p4 INT = NULL
AS
BEGIN
    SET NOCOUNT ON;
    SELECT CAST(0 AS INT) AS [JewelIndex], CAST(0 AS INT) AS [ItemType], CAST(0 AS INT) AS [ItemIndex], CAST(0 AS INT) AS [MainAttribute], CAST(0 AS INT) AS [JewelLevel], CAST(0 AS INT) AS [SetOption] WHERE 1 = 0;
END
GO

IF OBJECT_ID(N'dbo.IGC_PentagramInfoUpdate', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_PentagramInfoUpdate];
GO
CREATE PROCEDURE dbo.[IGC_PentagramInfoUpdate]
    @p1 INT = NULL,
    @p2 VARCHAR(128) = NULL,
    @p3 VARCHAR(128) = NULL,
    @p4 INT = NULL,
    @p5 INT = NULL,
    @p6 INT = NULL,
    @p7 INT = NULL,
    @p8 INT = NULL,
    @p9 INT = NULL,
    @p10 INT = NULL,
    @p11 INT = NULL,
    @p12 INT = NULL,
    @p13 INT = NULL,
    @p14 INT = NULL,
    @p15 INT = NULL,
    @p16 INT = NULL,
    @p17 INT = NULL,
    @p18 INT = NULL,
    @p19 INT = NULL,
    @p20 INT = NULL
AS
BEGIN
    SET NOCOUNT ON;
    SELECT CAST(0 AS INT) AS [Result], CAST(0 AS INT) AS [UserGuid], CAST('' AS VARCHAR(64)) AS [AccountID], CAST('' AS VARCHAR(64)) AS [Name], CAST(0 AS INT) AS [JewelPos];
END
GO

IF OBJECT_ID(N'dbo.IGC_PersonalStore_LoadAllStores', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_PersonalStore_LoadAllStores];
GO
CREATE PROCEDURE dbo.[IGC_PersonalStore_LoadAllStores]
AS
BEGIN
    SET NOCOUNT ON;
    SELECT CAST(0 AS INT) AS [id], CAST('' AS VARCHAR(64)) AS [account], CAST('' AS VARCHAR(64)) AS [name], CAST('' AS VARCHAR(64)) AS [store_title];
END
GO

IF OBJECT_ID(N'dbo.IGC_PersonalStore_LoadItem', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_PersonalStore_LoadItem];
GO
CREATE PROCEDURE dbo.[IGC_PersonalStore_LoadItem]
    @p1 INT = NULL
AS
BEGIN
    SET NOCOUNT ON;
    SELECT CAST(0 AS INT) AS [item_type], CAST(0 AS INT) AS [item_index], CAST(0 AS INT) AS [item_level], CAST(0 AS INT) AS [item_durability], CAST(0 AS INT) AS [item_skill], CAST(0 AS INT) AS [item_luck], CAST(0 AS INT) AS [item_option], CAST(0 AS INT) AS [item_exc_option], CAST(0 AS INT) AS [item_set_option], CAST(0 AS INT) AS [item_option_ex], CAST(0 AS INT) AS [item_joh_option], CAST(0 AS INT) AS [item_socket_1], CAST(0 AS INT) AS [item_socket_2], CAST(0 AS INT) AS [item_socket_3], CAST(0 AS INT) AS [item_socket_4], CAST(0 AS INT) AS [item_socket_5], CAST(0 AS INT) AS [item_socket_bonus], CAST(0 AS INT) AS [item_optslot_1], CAST(0 AS INT) AS [item_optslot_2], CAST(0 AS INT) AS [item_optslot_3], CAST(0 AS BIGINT) AS [item_serial], CAST(0 AS BIGINT) AS [item_muun_expire];
END
GO

IF OBJECT_ID(N'dbo.IGC_PersonalStore_LoadOffer', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_PersonalStore_LoadOffer];
GO
CREATE PROCEDURE dbo.[IGC_PersonalStore_LoadOffer]
    @p1 INT = NULL
AS
BEGIN
    SET NOCOUNT ON;
    SELECT CAST(0 AS INT) AS [offer_type], CAST(0 AS INT) AS [price_money], CAST(0 AS INT) AS [price_bless], CAST(0 AS INT) AS [price_soul];
END
GO

IF OBJECT_ID(N'dbo.IGC_PlayTimeEventLoad', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_PlayTimeEventLoad];
GO
CREATE PROCEDURE dbo.[IGC_PlayTimeEventLoad]
    @p1 VARCHAR(128) = NULL
AS
BEGIN
    SET NOCOUNT ON;
    SELECT CAST(0 AS INT) AS [CompleteGrade], CAST(0 AS INT) AS [ItemRecvGrade], CAST(0 AS INT) AS [PlayTime];
END
GO

IF OBJECT_ID(N'dbo.IGC_PlayTimeEventSave', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_PlayTimeEventSave];
GO
CREATE PROCEDURE dbo.[IGC_PlayTimeEventSave]
    @p1 VARCHAR(128) = NULL,
    @p2 INT = NULL,
    @p3 INT = NULL,
    @p4 INT = NULL
AS
BEGIN
    SET NOCOUNT ON;
    RETURN 0;
END
GO

IF OBJECT_ID(N'dbo.IGC_RealmItemDropReset', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_RealmItemDropReset];
GO
CREATE PROCEDURE dbo.[IGC_RealmItemDropReset]
AS
BEGIN
    SET NOCOUNT ON;
    RETURN 0;
END
GO

IF OBJECT_ID(N'dbo.IGC_RealmItemDropUpdate', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_RealmItemDropUpdate];
GO
CREATE PROCEDURE dbo.[IGC_RealmItemDropUpdate]
    @p1 INT = NULL,
    @p2 INT = NULL
AS
BEGIN
    SET NOCOUNT ON;
    RETURN 0;
END
GO

IF OBJECT_ID(N'dbo.IGC_ResetInfoLoad', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_ResetInfoLoad];
GO
CREATE PROCEDURE dbo.[IGC_ResetInfoLoad]
    @p1 INT = NULL
AS
BEGIN
    SET NOCOUNT ON;
    SELECT CAST(0 AS INT) AS [resets_today];
END
GO

IF OBJECT_ID(N'dbo.IGC_ResetInfoReset', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_ResetInfoReset];
GO
CREATE PROCEDURE dbo.[IGC_ResetInfoReset]
    @p1 INT = NULL
AS
BEGIN
    SET NOCOUNT ON;
    RETURN 0;
END
GO

IF OBJECT_ID(N'dbo.IGC_ResetInfoSave', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_ResetInfoSave];
GO
CREATE PROCEDURE dbo.[IGC_ResetInfoSave]
    @p1 INT = NULL,
    @p2 INT = NULL
AS
BEGIN
    SET NOCOUNT ON;
    RETURN 0;
END
GO

IF OBJECT_ID(N'dbo.IGC_SaveAutoStat', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_SaveAutoStat];
GO
CREATE PROCEDURE dbo.[IGC_SaveAutoStat]
    @p1 INT = NULL,
    @p2 INT = NULL,
    @p3 INT = NULL,
    @p4 INT = NULL,
    @p5 INT = NULL,
    @p6 INT = NULL,
    @p7 INT = NULL,
    @p8 INT = NULL,
    @p9 INT = NULL,
    @p10 INT = NULL,
    @p11 INT = NULL,
    @p12 INT = NULL,
    @p13 INT = NULL,
    @p14 INT = NULL,
    @p15 INT = NULL
AS
BEGIN
    SET NOCOUNT ON;
    RETURN 0;
END
GO

IF OBJECT_ID(N'dbo.IGC_SaveGuideQuestInfo', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_SaveGuideQuestInfo];
GO
CREATE PROCEDURE dbo.[IGC_SaveGuideQuestInfo]
    @p1 INT = NULL,
    @p2 INT = NULL,
    @p3 INT = NULL,
    @p4 INT = NULL,
    @p5 BIGINT = NULL
AS
BEGIN
    SET NOCOUNT ON;
    RETURN 0;
END
GO

IF OBJECT_ID(N'dbo.IGC_SaveItemBankInfo', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_SaveItemBankInfo];
GO
CREATE PROCEDURE dbo.[IGC_SaveItemBankInfo]
    @p1 INT = NULL,
    @p2 INT = NULL,
    @p3 INT = NULL,
    @p4 INT = NULL
AS
BEGIN
    SET NOCOUNT ON;
    RETURN 0;
END
GO

IF OBJECT_ID(N'dbo.IGC_SaveMonsterKillCountData', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_SaveMonsterKillCountData];
GO
CREATE PROCEDURE dbo.[IGC_SaveMonsterKillCountData]
    @p1 INT = NULL,
    @p2 INT = NULL,
    @p3 INT = NULL
AS
BEGIN
    SET NOCOUNT ON;
    RETURN 0;
END
GO

IF OBJECT_ID(N'dbo.IGC_SaveMuQuestInfo', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_SaveMuQuestInfo];
GO
CREATE PROCEDURE dbo.[IGC_SaveMuQuestInfo]
    @p1 INT = NULL,
    @p2 INT = NULL,
    @p3 INT = NULL,
    @p4 INT = NULL,
    @p5 BIGINT = NULL
AS
BEGIN
    SET NOCOUNT ON;
    RETURN 0;
END
GO

IF OBJECT_ID(N'dbo.IGC_SetDeleteMuRummy', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_SetDeleteMuRummy];
GO
CREATE PROCEDURE dbo.[IGC_SetDeleteMuRummy]
    @p1 VARCHAR(128) = NULL,
    @p2 VARCHAR(128) = NULL
AS
BEGIN
    SET NOCOUNT ON;
    RETURN 0;
END
GO

IF OBJECT_ID(N'dbo.IGC_SetInsertMuRummy', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_SetInsertMuRummy];
GO
CREATE PROCEDURE dbo.[IGC_SetInsertMuRummy]
    @p1 VARCHAR(128) = NULL,
    @p2 VARCHAR(128) = NULL,
    @p3 INT = NULL,
    @p4 INT = NULL,
    @p5 INT = NULL,
    @p6 INT = NULL,
    @p7 INT = NULL
AS
BEGIN
    SET NOCOUNT ON;
    RETURN 0;
END
GO

IF OBJECT_ID(N'dbo.IGC_SetSaveMuRummyInfo', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_SetSaveMuRummyInfo];
GO
CREATE PROCEDURE dbo.[IGC_SetSaveMuRummyInfo]
    @p1 VARCHAR(128) = NULL,
    @p2 VARCHAR(128) = NULL,
    @p3 INT = NULL,
    @p4 INT = NULL,
    @p5 INT = NULL
AS
BEGIN
    SET NOCOUNT ON;
    RETURN 0;
END
GO

IF OBJECT_ID(N'dbo.IGC_SetSaveMuRummyLog', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_SetSaveMuRummyLog];
GO
CREATE PROCEDURE dbo.[IGC_SetSaveMuRummyLog]
    @p1 VARCHAR(128) = NULL,
    @p2 VARCHAR(128) = NULL,
    @p3 INT = NULL
AS
BEGIN
    SET NOCOUNT ON;
    RETURN 0;
END
GO

IF OBJECT_ID(N'dbo.IGC_SetSaveRestoreInventory', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_SetSaveRestoreInventory];
GO
CREATE PROCEDURE dbo.[IGC_SetSaveRestoreInventory]
    @AccountID VARCHAR(10) = NULL,
    @Name      VARCHAR(10) = NULL,
    @Inventory VARBINARY(MAX) = NULL
AS
BEGIN
    SET NOCOUNT ON;
    IF EXISTS (SELECT 1 FROM dbo.IGC_RestoreInventory WHERE Name = @Name)
    BEGIN
        UPDATE dbo.IGC_RestoreInventory
        SET Inventory = @Inventory
        WHERE Name = @Name;
    END
    ELSE
    BEGIN
        INSERT INTO dbo.IGC_RestoreInventory (Name, Inventory)
        VALUES (@Name, @Inventory);
    END
    RETURN 0;
END
GO

IF OBJECT_ID(N'dbo.IGC_SetSelectMuRummy', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_SetSelectMuRummy];
GO
CREATE PROCEDURE dbo.[IGC_SetSelectMuRummy]
    @p1 VARCHAR(128) = NULL,
    @p2 VARCHAR(128) = NULL
AS
BEGIN
    SET NOCOUNT ON;
    SELECT CAST(0 AS INT) AS [mTotalScore], CAST(0 AS INT) AS [mGameType], CAST(0 AS INT) AS [mSPUseCnt], CAST(0 AS INT) AS [mColor], CAST(0 AS INT) AS [mNumber], CAST(0 AS INT) AS [mPosition], CAST(0 AS INT) AS [mStatus], CAST(0 AS INT) AS [mSequence] WHERE 1 = 0;
END
GO

IF OBJECT_ID(N'dbo.IGC_SetUpdateMuRummy', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_SetUpdateMuRummy];
GO
CREATE PROCEDURE dbo.[IGC_SetUpdateMuRummy]
    @p1 VARCHAR(128) = NULL,
    @p2 VARCHAR(128) = NULL,
    @p3 INT = NULL,
    @p4 INT = NULL,
    @p5 INT = NULL
AS
BEGIN
    SET NOCOUNT ON;
    RETURN 0;
END
GO

IF OBJECT_ID(N'dbo.IGC_Set_ManualPlayServer_PlayTime', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_Set_ManualPlayServer_PlayTime];
GO
CREATE PROCEDURE dbo.[IGC_Set_ManualPlayServer_PlayTime]
    @p1 VARCHAR(128) = NULL,
    @p2 BIGINT = NULL,
    @p3 BIGINT = NULL
AS
BEGIN
    SET NOCOUNT ON;
    RETURN 0;
END
GO

IF OBJECT_ID(N'dbo.IGC_WingCoreInfoDelete', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_WingCoreInfoDelete];
GO
CREATE PROCEDURE dbo.[IGC_WingCoreInfoDelete]
    @p1 INT = NULL,
    @p2 VARCHAR(128) = NULL,
    @p3 VARCHAR(128) = NULL,
    @p4 INT = NULL,
    @p5 INT = NULL
AS
BEGIN
    SET NOCOUNT ON;
    RETURN 0;
END
GO

IF OBJECT_ID(N'dbo.IGC_WingCoreInfoSelect', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_WingCoreInfoSelect];
GO
CREATE PROCEDURE dbo.[IGC_WingCoreInfoSelect]
    @p1 INT = NULL,
    @p2 VARCHAR(128) = NULL,
    @p3 VARCHAR(128) = NULL,
    @p4 INT = NULL
AS
BEGIN
    SET NOCOUNT ON;
    SELECT CAST(0 AS INT) AS [CoreIndex], CAST(0 AS INT) AS [ItemType], CAST(0 AS INT) AS [CoreLevel], CAST(0 AS INT) AS [Option1], CAST(0 AS INT) AS [Option2] WHERE 1 = 0;
END
GO

IF OBJECT_ID(N'dbo.IGC_WingCoreInfoSelectOne', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_WingCoreInfoSelectOne];
GO
CREATE PROCEDURE dbo.[IGC_WingCoreInfoSelectOne]
    @p1 VARCHAR(128) = NULL,
    @p2 VARCHAR(128) = NULL,
    @p3 INT = NULL,
    @p4 INT = NULL
AS
BEGIN
    SET NOCOUNT ON;
    SELECT CAST(0 AS INT) AS [CoreIndex], CAST(0 AS INT) AS [ItemType], CAST(0 AS INT) AS [CoreLevel], CAST(0 AS INT) AS [Option1], CAST(0 AS INT) AS [Option2] WHERE 1 = 0;
END
GO

IF OBJECT_ID(N'dbo.IGC_WingCoreInfoUpdate', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_WingCoreInfoUpdate];
GO
CREATE PROCEDURE dbo.[IGC_WingCoreInfoUpdate]
    @p1 INT = NULL,
    @p2 VARCHAR(128) = NULL,
    @p3 VARCHAR(128) = NULL,
    @p4 INT = NULL,
    @p5 INT = NULL,
    @p6 INT = NULL,
    @p7 INT = NULL,
    @p8 INT = NULL,
    @p9 INT = NULL
AS
BEGIN
    SET NOCOUNT ON;
    RETURN 0;
END
GO

IF OBJECT_ID(N'dbo.IGC_SkinShop_Load', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_SkinShop_Load];
GO
CREATE PROCEDURE dbo.[IGC_SkinShop_Load]
    @CharId INT
AS
BEGIN
    SET NOCOUNT ON;
    SELECT
        SkinId,
        CAST(Permanent AS INT) AS Permanent,
        CASE
            WHEN Permanent = 1 THEN 0
            WHEN ExpireAt IS NULL OR ExpireAt <= GETDATE() THEN 0
            ELSE DATEDIFF(SECOND, GETDATE(), ExpireAt)
        END AS SecondsLeft,
        CAST(Active AS INT) AS Active
    FROM dbo.IGC_SkinShop
    WHERE CharId = @CharId;
END
GO

IF OBJECT_ID(N'dbo.IGC_SkinShop_SetActive', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_SkinShop_SetActive];
GO
CREATE PROCEDURE dbo.[IGC_SkinShop_SetActive]
    @CharId INT,
    @SkinId INT
AS
BEGIN
    SET NOCOUNT ON;
    UPDATE dbo.IGC_SkinShop
    SET Active = CASE WHEN SkinId = @SkinId THEN 1 ELSE 0 END
    WHERE CharId = @CharId;
    RETURN 0;
END
GO

IF OBJECT_ID(N'dbo.IGC_SkinShop_Grant', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_SkinShop_Grant];
GO
CREATE PROCEDURE dbo.[IGC_SkinShop_Grant]
    @CharId   INT,
    @SkinId   INT,
    @Seconds  INT,
    @OptIndex INT,
    @Price    INT,
    @Coin     INT
AS
BEGIN
    SET NOCOUNT ON;
    DECLARE @Now DATETIME2 = GETDATE();

    IF EXISTS (SELECT 1 FROM dbo.IGC_SkinShop WHERE CharId = @CharId AND SkinId = @SkinId)
    BEGIN
        UPDATE dbo.IGC_SkinShop
        SET
            Permanent   = CASE WHEN @Seconds <= 0 THEN 1 ELSE Permanent END,
            ExpireAt    = CASE
                              WHEN @Seconds <= 0 OR Permanent = 1 THEN NULL
                              ELSE DATEADD(SECOND, @Seconds, CASE WHEN ExpireAt > @Now THEN ExpireAt ELSE @Now END)
                          END,
            OptionIndex = @OptIndex,
            LastPrice   = @Price,
            LastCoin    = @Coin
        WHERE CharId = @CharId AND SkinId = @SkinId;
    END
    ELSE
    BEGIN
        INSERT INTO dbo.IGC_SkinShop (CharId, SkinId, Permanent, ExpireAt, Active, OptionIndex, LastPrice, LastCoin)
        VALUES (
            @CharId,
            @SkinId,
            CASE WHEN @Seconds <= 0 THEN 1 ELSE 0 END,
            CASE WHEN @Seconds <= 0 THEN NULL ELSE DATEADD(SECOND, @Seconds, @Now) END,
            0,
            @OptIndex,
            @Price,
            @Coin
        );
    END
    RETURN 0;
END
GO

IF OBJECT_ID(N'dbo.IGC_CoinExchange_LoadDaily', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_CoinExchange_LoadDaily];
GO
CREATE PROCEDURE dbo.[IGC_CoinExchange_LoadDaily]
    @CharId INT
AS
BEGIN
    SET NOCOUNT ON;
    SELECT ISNULL(SUM(SpentWCoin), 0) AS UsedWCoin
    FROM dbo.IGC_CoinExchangeHistory
    WHERE CharId = @CharId AND CreatedAt >= CAST(GETDATE() AS DATE);
END
GO

IF OBJECT_ID(N'dbo.IGC_CoinExchange_LoadHistory', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_CoinExchange_LoadHistory];
GO
CREATE PROCEDURE dbo.[IGC_CoinExchange_LoadHistory]
    @CharId  INT,
    @MaxRows INT
AS
BEGIN
    SET NOCOUNT ON;
    SELECT TOP (@MaxRows)
        CONVERT(VARCHAR(16), CreatedAt, 120) AS ConvertLabel,
        SpentWCoin,
        GainedRuud
    FROM dbo.IGC_CoinExchangeHistory
    WHERE CharId = @CharId
    ORDER BY Id DESC;
END
GO

IF OBJECT_ID(N'dbo.IGC_CoinExchange_AddConversion', N'P') IS NOT NULL
    DROP PROCEDURE dbo.[IGC_CoinExchange_AddConversion];
GO
CREATE PROCEDURE dbo.[IGC_CoinExchange_AddConversion]
    @CharId INT,
    @Amount INT,
    @Gained INT
AS
BEGIN
    SET NOCOUNT ON;
    INSERT INTO dbo.IGC_CoinExchangeHistory (CharId, SpentWCoin, GainedRuud)
    VALUES (@CharId, @Amount, @Gained);
    RETURN 0;
END
GO
