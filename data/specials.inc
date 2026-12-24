@ 'requests_effects' should be set to 1 if the special contains a call
@ to 'Script_RequestEffects', which allows it to be analyzed with
@ 'RunScriptImmediatelyUntilEffect'.
.macro def_special ptr:req, requests_effects=0
.global SPECIAL_\ptr
.set SPECIAL_\ptr, __special__
.set __special__, __special__ + 1
	.if \requests_effects == 0
	.4byte \ptr
	.else
	.4byte \ptr + ROM_SIZE
	.endif
.endm

.set __special__, 0
		.align 2
gSpecials::
	def_special HealPlayerParty
	def_special SetCableClubWarp
	def_special DoCableClubWarp
	def_special ReturnFromLinkRoom
	def_special CleanupLinkRoomState
	def_special ExitLinkRoom
	def_special SetPlayerSecretBase
	def_special CheckPlayerHasSecretBase
	def_special EnterSecretBase
	def_special ClearAndLeaveSecretBase
	def_special MoveOutOfSecretBase
	def_special IsCurSecretBaseOwnedByAnotherPlayer
	def_special GetCurSecretBaseRegistrationValidity
	def_special ToggleCurSecretBaseRegistry
	def_special ShowSecretBaseDecorationMenu
	def_special ShowSecretBaseRegistryMenu
	def_special PrepSecretBaseBattleFlags
	def_special GetSecretBaseOwnerAndState
	def_special InitSecretBaseDecorationSprites
	def_special SetDecoration
	def_special GetObjectEventLocalIdByFlag
	def_special GetSecretBaseTypeInFrontOfPlayer
	def_special SetSecretBaseOwnerGfxId
	def_special PutAwayDecorationIteration
	def_special EnterNewlyCreatedSecretBase
	def_special SetBattledOwnerFromResult
	def_special DoSecretBasePCTurnOffEffect
	def_special RecordMixingPlayerSpotTriggered
	def_special TryBattleLinkup
	def_special TryTradeLinkup
	def_special TryRecordMixLinkup
	def_special ValidateMixingGameLanguage
	def_special CloseLink
	def_special ColosseumPlayerSpotTriggered
	def_special PlayerEnteredTradeSeat
	def_special Script_StartWiredTrade
	def_special CableClubSaveGame
	def_special TryBerryBlenderLinkup
	def_special GetLinkPartnerNames
	def_special SpawnLinkPartnerObjectEvent
	def_special SavePlayerParty
	def_special LoadPlayerParty
	def_special ChooseHalfPartyForBattle
	def_special Script_ShowLinkTrainerCard
	def_special ObjectEventInteractionGetBerryTreeData
	def_special ObjectEventInteractionGetBerryName
	def_special ObjectEventInteractionGetBerryCountString
	def_special Bag_ChooseBerry
	def_special ObjectEventInteractionPlantBerryTree
	def_special ObjectEventInteractionPickBerryTree
	def_special ObjectEventInteractionRemoveBerryTree
	def_special ObjectEventInteractionWaterBerryTree
	def_special PlayerHasBerries
	def_special IsEnigmaBerryValid
	def_special GetTrainerBattleMode
	def_special ShowTrainerIntroSpeech
	def_special ShowTrainerCantBattleSpeech
	def_special GetTrainerFlag
	def_special DoTrainerApproach
	def_special PlayTrainerEncounterMusic
	def_special ShouldTryRematchBattle
	def_special IsTrainerReadyForRematch
	def_special BattleSetup_StartRematchBattle
	def_special ShowPokemonStorageSystemPC
	def_special HasEnoughMonsForDoubleBattle
	def_special TurnOffTVScreen
	def_special DoTVShow
	def_special DoPokeNews
	def_special GetRandomActiveShowIdx
	def_special GetSelectedTVShow
	def_special InterviewBefore
	def_special InterviewAfter
	def_special IsLeadMonNicknamedOrNotEnglish
	def_special SetContestCategoryStringVarForInterview
	def_special GetNextActiveShowIfMassOutbreak
	def_special IsTVShowAlreadyInQueue
	def_special CheckForPlayersHouseNews
	def_special GetMomOrDadStringForTVMessage
	def_special ResetTVShowState
	def_special GetContestWinnerId
	def_special GetContestPlayerId
	def_special GetNpcContestantLocalId
	def_special BufferContestWinnerTrainerName
	def_special BufferContestWinnerMonName
	def_special BufferContestTrainerAndMonNames
	def_special GetContestMonConditionRanking
	def_special SetContestTrainerGfxIds
	def_special TryEnterContestMon
	def_special GetContestantNamesAtRank
	def_special SetLinkContestPlayerGfx
	def_special GetContestMonCondition
	def_special HasMonWonThisContestBefore
	def_special GiveMonContestRibbon
	def_special IsContestDebugActive
	def_special GiveMonArtistRibbon
	def_special TryContestGModeLinkup
	def_special SaveGame
	def_special DoWateringBerryTreeAnim
	def_special ShowEasyChatScreen
	def_special ShowEasyChatProfile
	def_special Script_GetCurrentMauvilleMan
	def_special HasBardSongBeenChanged
	def_special SaveBardSongLyrics
	def_special HasHipsterTaughtWord
	def_special SetHipsterTaughtWord
	def_special HipsterTryTeachWord
	def_special PlayBardSong
	def_special SetMauvilleOldManObjEventGfx
	def_special GenerateGiddyLine
	def_special GiddyShouldTellAnotherTale
	def_special StorytellerGetFreeStorySlot
	def_special Script_StorytellerDisplayStory
	def_special StorytellerStoryListMenu
	def_special StorytellerUpdateStat
	def_special Script_StorytellerInitializeRandomStat
	def_special HasStorytellerAlreadyRecorded
	def_special TraderMenuGetDecoration
	def_special GetTraderTradedFlag
	def_special DoesPlayerHaveNoDecorations
	def_special IsDecorationCategoryFull
	def_special TraderShowDecorationMenu
	def_special TraderDoDecorationTrade
	def_special GetSeedotSizeRecordInfo
	def_special CompareSeedotSize
	def_special GetLotadSizeRecordInfo
	def_special CompareLotadSize
	def_special TryPutNameRaterShowOnTheAir
	def_special BufferMonNickname
	def_special IsMonOTIDNotPlayers
	def_special BufferTrendyPhraseString
	def_special IsTrendyPhraseBoring
	def_special BufferDeepLinkPhrase
	def_special GetDewfordHallPaintingNameIndex
	def_special SwapRegisteredBike
	def_special CalculatePlayerPartyCount
	def_special CountPartyNonEggMons
	def_special CountPartyAliveNonEggMons_IgnoreVar0x8004Slot
	def_special ShouldReadyContestArtist
	def_special SaveMuseumContestPainting
	def_special DoesContestCategoryHaveMuseumPainting
	def_special CountPlayerMuseumPaintings
	def_special ShowContestPainting  @ Unused, redundant with showcontestpainting command
	def_special MauvilleGymSetDefaultBarriers
	def_special MauvilleGymPressSwitch
	def_special ShowFieldMessageStringVar4
	def_special DrawWholeMapView
	def_special StorePlayerCoordsInVars
	def_special MauvilleGymDeactivatePuzzle
	def_special PetalburgGymSlideOpenRoomDoors
	def_special PetalburgGymUnlockRoomDoors
	def_special GetPlayerTrainerIdOnesDigit
	def_special GetPlayerBigGuyGirlString
	def_special GetRivalSonDaughterString
	def_special SetHiddenItemFlag
	def_special CableCarWarp
	def_special CableCar
	def_special Overworld_PlaySpecialMapMusic
	def_special StartWallClock
	def_special Special_ViewWallClock
	def_special ChooseStarter
	def_special StartWallyTutorialBattle
	def_special ChangePokemonNickname
	def_special ChoosePartyMon
	def_special GetFirstFreePokeblockSlot
	def_special DoBerryBlending
	def_special PlayRoulette
	def_special IsFanClubMemberFanOfPlayer
	def_special GetNumFansOfPlayerInTrainerFanClub
	def_special BufferFanClubTrainerName
	def_special TryLoseFansFromPlayTimeAfterLinkBattle
	def_special TryLoseFansFromPlayTime
	def_special SetPlayerGotFirstFans
	def_special UpdateTrainerFanClubGameClear
	def_special Script_TryGainNewFanFromCounter
	def_special RockSmashWildEncounter
	def_special GabbyAndTyGetBattleNum
	def_special GabbyAndTyAfterInterview
	def_special GabbyAndTyBeforeInterview
	def_special DoTVShowInSearchOfTrainers
	def_special IsGabbyAndTyShowOnTheAir
	def_special GabbyAndTyGetLastQuote
	def_special GabbyAndTyGetLastBattleTrivia
	def_special GetGabbyAndTyLocalIds
	def_special GetBattleOutcome
	def_special GetDaycareMonNicknames
	def_special GetDaycareState
	def_special RejectEggFromDayCare
	def_special GiveEggFromDaycare
	def_special SetDaycareCompatibilityString
	def_special GetSelectedMonNicknameAndSpecies
	def_special StoreSelectedPokemonInDaycare
	def_special ChooseSendDaycareMon
	def_special ShowDaycareLevelMenu
	def_special GetNumLevelsGainedFromDaycare
	def_special GetDaycareCost
	def_special TakePokemonFromDaycare
	def_special ScriptHatchMon
	def_special EggHatch
	def_special CheckDaycareMonReceivedMail
	def_special ShowLinkBattleRecords
	def_special IsEnoughForCostInVar0x8005
	def_special SubtractMoneyFromVar0x8005
	def_special TryFieldPoisonWhiteOut
	def_special SetCB2WhiteOut
	def_special RotatingGate_InitPuzzle
	def_special RotatingGate_InitPuzzleAndGraphics
	def_special SetSSTidalFlag
	def_special ResetSSTidalFlag
	def_special EnterSafariMode
	def_special ExitSafariMode
	def_special GetPokeblockFeederInFront
	def_special OpenPokeblockCaseOnFeeder
	def_special IsMirageIslandPresent
	def_special UpdateShoalTideFlag
	def_special InitBirchState
	def_special ScriptGetPokedexInfo
	def_special ShowPokedexRatingMessage
	def_special DoPCTurnOnEffect
	def_special DoPCTurnOffEffect
	def_special SetDeptStoreFloor
	def_special DoLotteryCornerComputerEffect
	def_special EndLotteryCornerComputerEffect
	def_special ChooseMonForMoveRelearner
	def_special MoveDeleterChooseMoveToForget
	def_special MoveDeleterForgetMove
	def_special BufferMoveDeleterNicknameAndMove
	def_special GetNumMovesSelectedMonHas
	def_special TeachMoveRelearnerMove
	def_special GetRecordedCyclingRoadResults
	def_special Special_BeginCyclingRoadChallenge
	def_special GetPlayerAvatarBike
	def_special FinishCyclingRoadChallenge
	def_special UpdateCyclingRoadState
	def_special GetLeadMonFriendshipScore
	def_special CallFrontierUtilFunc
	def_special CallBattleTowerFunc
	def_special CallBattleDomeFunction
	def_special CallBattlePalaceFunction
	def_special CopyEReaderTrainerGreeting
	def_special DoSpecialTrainerBattle
	def_special CallBattleArenaFunction
	def_special CallBattleFactoryFunction
	def_special CallBattlePikeFunction
	def_special CallBattlePyramidFunction
	def_special StopMapMusic
	def_special CallVerdanturfTentFunction
	def_special CallFallarborTentFunction
	def_special CallSlateportTentFunction
	def_special ChoosePartyForBattleFrontier
	def_special ValidateEReaderTrainer
	def_special GetBattleTowerSinglesStreak
	def_special ReducePlayerPartyToSelectedMons
	def_special BedroomPC
	def_special PlayerPC
	def_special FieldShowRegionMap
	def_special GetInGameTradeSpeciesInfo
	def_special CreateInGameTradePokemon
	def_special DoInGameTradeScene
	def_special GetTradeSpecies
	def_special GetWeekCount
	def_special RetrieveLotteryNumber
	def_special PickLotteryCornerTicket
	def_special ShowBerryBlenderRecordWindow
	def_special ResetTrickHouseNuggetFlag
	def_special SetTrickHouseNuggetFlag
	def_special ScriptMenu_CreatePCMultichoice
	def_special AccessHallOfFamePC
	def_special Special_ShowDiploma
	def_special CheckLeadMonCool
	def_special CheckLeadMonBeauty
	def_special CheckLeadMonCute
	def_special CheckLeadMonSmart
	def_special CheckLeadMonTough
	def_special LookThroughPorthole
	def_special DoSoftReset
	def_special GameClear
	def_special MoveElevator
	def_special ShowGlassWorkshopMenu
	def_special SpawnCameraObject
	def_special RemoveCameraObject
	def_special GetPokeblockNameByMonNature
	def_special GetSecretBaseNearbyMapName
	def_special CheckRelicanthWailord
	def_special ShouldDoBrailleRegirockEffectOld
	def_special DoOrbEffect
	def_special FadeOutOrbEffect
	def_special WaitWeather
	def_special BufferEReaderTrainerName
	def_special GetSlotMachineId
	def_special GetPlayerFacingDirection, requests_effects=TRUE
	def_special FoundAbandonedShipRoom1Key
	def_special FoundAbandonedShipRoom2Key
	def_special FoundAbandonedShipRoom4Key
	def_special FoundAbandonedShipRoom6Key
	def_special LeadMonHasEffortRibbon
	def_special GiveLeadMonEffortRibbon
	def_special Special_AreLeadMonEVsMaxedOut
	def_special Script_FacePlayer
	def_special Script_ClearHeldMovement
	def_special InitRoamer
	def_special InitKantoRoamers
	def_special TryUpdateRusturfTunnelState
	def_special IsGrassTypeInParty
	def_special DoContestHallWarp
	def_special LoadWallyZigzagoon
	def_special IsStarterInParty
	def_special CopyCurSecretBaseOwnerName_StrVar1
	def_special ScriptCheckFreePokemonStorageSpace
	def_special DoSealedChamberShakingEffect_Long
	def_special ShowDeptStoreElevatorFloorSelect
	def_special InteractWithShieldOrTVDecoration
	def_special IsPokerusInParty
	def_special SetSootopolisGymCrackedIceMetatiles
	def_special ShakeCamera
	def_special StartGroudonKyogreBattle
	def_special BattleSetup_StartLegendaryBattle
	def_special StartRegiBattle
	def_special SetTrainerFacingDirection
	def_special DoSealedChamberShakingEffect_Short
	def_special FoundBlackGlasses
	def_special StartDroughtWeatherBlend
	def_special DoDiveWarp
	def_special DoFallWarp
	def_special ShowContestEntryMonPic
	def_special HideContestEntryMonPic
	def_special SetEReaderTrainerGfxId
	def_special BattleSetup_StartLatiBattle
	def_special SetRoute119Weather
	def_special SetRoute123Weather
	def_special GetContestMultiplayerId
	def_special ScriptGetPartyMonSpecies
	def_special IsSelectedMonEgg
	def_special HasMovesToRelearn
	def_special TryInitBattleTowerAwardManObjectEvent
	def_special MoveOutOfSecretBaseFromOutside
	def_special LoadPlayerBag
	def_special Script_FadeOutMapMusic
	def_special SetPacifidlogTMReceivedDay
	def_special GetDaysUntilPacifidlogTMAvailable
	def_special HasAllHoennMons
	def_special MonOTNameNotPlayer
	def_special BufferLottoTicketNumber
	def_special TryHideBattleTowerReporter
	def_special DoesPartyHaveEnigmaBerry
	def_special GenerateContestRand
	def_special SetChampionSaveWarp
	def_special TryPutTreasureInvestigatorsOnAir
	def_special TryPutLotteryWinnerReportOnAir
	def_special TryPutTrainerFanClubOnAir
	def_special ShouldHideFanClubInterviewer
	def_special ShowGlassWorkshopMenu
	def_special PutFanClubSpecialOnTheAir
	def_special IncrementDailyPlantedBerries
	def_special IncrementDailyPickedBerries
	def_special InitSecretBaseVars
	def_special CheckInteractedWithFriendsSandOrnament
	def_special DeclinedSecretBaseBattle
	def_special DrewSecretBaseBattle
	def_special WonSecretBaseBattle
	def_special LostSecretBaseBattle
	def_special CheckInteractedWithFriendsDollDecor
	def_special CheckInteractedWithFriendsCushionDecor
	def_special CheckInteractedWithFriendsFurnitureBottom
	def_special CheckInteractedWithFriendsFurnitureMiddle
	def_special CheckInteractedWithFriendsFurnitureTop
	def_special CheckInteractedWithFriendsPosterDecor
	def_special SetLilycoveLadyGfx
	def_special Script_GetLilycoveLadyId
	def_special GetFavorLadyState
	def_special BufferFavorLadyRequest
	def_special HasAnotherPlayerGivenFavorLadyItem
	def_special BufferFavorLadyItemName
	def_special BufferFavorLadyPlayerName
	def_special DidFavorLadyLikeItem
	def_special Script_FavorLadyOpenBagMenu
	def_special Script_DoesFavorLadyLikeItem
	def_special IsFavorLadyThresholdMet
	def_special FavorLadyGetPrize
	def_special SetFavorLadyState_Complete
	def_special GetQuizLadyState
	def_special GetQuizAuthor
	def_special IsQuizLadyWaitingForChallenger
	def_special QuizLadyShowQuizQuestion
	def_special QuizLadyGetPlayerAnswer
	def_special IsQuizAnswerCorrect
	def_special BufferQuizPrizeItem
	def_special SetQuizLadyState_Complete
	def_special BufferQuizAuthorNameAndCheckIfLady
	def_special SetQuizLadyState_GivePrize
	def_special ClearQuizLadyPlayerAnswer
	def_special Script_QuizLadyOpenBagMenu
	def_special ClearQuizLadyQuestionAndAnswer
	def_special QuizLadySetCustomQuestion
	def_special QuizLadyTakePrizeForCustomQuiz
	def_special GetMysteryGiftCardStat
	def_special QuizLadyRecordCustomQuizData
	def_special QuizLadySetWaitingForChallenger
	def_special BufferQuizCorrectAnswer
	def_special BufferQuizPrizeName
	def_special QuizLadyPickNewQuestion
	def_special ShouldContestLadyShowGoOnAir
	def_special HasPlayerGivenContestLadyPokeblock
	def_special Script_BufferContestLadyCategoryAndMonName
	def_special OpenPokeblockCaseForContestLady
	def_special SetContestLadyGivenPokeblock
	def_special GetContestLadyMonSpecies
	def_special GetContestLadyCategory
	def_special PutLilycoveContestLadyShowOnTheAir
	def_special CloseBattlePikeCurtain
	def_special CallApprenticeFunction
	def_special ShouldTryGetTrainerScript
	def_special ShowMapNamePopup
	def_special ShowMapNamePopup
	def_special DoMirageTowerCeilingCrumble
	def_special SetMirageTowerVisibility
	def_special StartPlayerDescendMirageTower
	def_special BufferTMHMMoveName
	def_special IsWirelessAdapterConnected
	def_special TryBecomeLinkLeader
	def_special TryJoinLinkGroup
	def_special RunUnionRoom
	def_special ShowWirelessCommunicationScreen
	def_special InitUnionRoom
	def_special BufferUnionRoomPlayerName
	def_special WonderNews_GetRewardInfo
	def_special ChooseMonForWirelessMinigame
	def_special Script_ResetUnionRoomTrade
	def_special IsBadEggInParty
	def_special ValidateSavedWonderCard
	def_special HasAtLeastOneBerry
	def_special IsPokemonJumpSpeciesInParty
	def_special ShowPokemonJumpRecords
	def_special IsDodrioInParty
	def_special ShowDodrioBerryPickingRecords
	def_special OffsetCameraForBattle
	def_special GetDeptStoreDefaultFloorChoice
	def_special BufferVarsForIVRater
	def_special LinkContestWaitForConnection
	def_special GetWirelessCommType
	def_special LinkContestTryShowWirelessIndicator
	def_special LinkContestTryHideWirelessIndicator
	def_special IsWirelessContest
	def_special ShowRankingHallRecordsWindow
	def_special ScrollRankingHallRecordsWindow
	def_special ShowFrontierManiacMessage
	def_special IsContestWithRSPlayer
	def_special ClearLinkContestFlags
	def_special TryContestEModeLinkup
	def_special ShowScrollableMultichoice
	def_special ScrollableMultichoice_TryReturnToList
	def_special BufferBattleTowerElevatorFloors
	def_special TryStoreHeldItemsInPyramidBag
	def_special ChooseItemsToTossFromPyramidBag
	def_special DoBattlePyramidMonsHaveHeldItem
	def_special BattlePyramidChooseMonHeldItems
	def_special SetBattleTowerLinkPlayerGfx
	def_special ShowNatureGirlMessage
	def_special ShowBattlePointsWindow
	def_special UpdateBattlePointsWindow
	def_special CloseBattlePointsWindow
	def_special GiveFrontierBattlePoints
	def_special TakeFrontierBattlePoints
	def_special GetFrontierBattlePoints
	def_special ShowFrontierExchangeCornerItemIconWindow
	def_special CloseFrontierExchangeCornerItemIconWindow
	def_special CreateBPVitaminShop
	def_special CreateBPHoldItemShop
	def_special CreateBPDecorShop1
	def_special CreateBPDecorShop2
	def_special CreateBPPokeBallShop
	def_special CreateBPHoldItemShop2
	def_special CreateBPPowerShop
	def_special CreateKurtBallShop
	def_special DisplayBerryPowderVendorMenu
	def_special RemoveBerryPowderVendorMenu
	def_special HasEnoughBerryPowder
	def_special TakeBerryPowder
	def_special PrintPlayerBerryPowderAmount
	def_special ShowFrontierGamblerLookingMessage
	def_special ShowFrontierGamblerGoMessage
	def_special Script_DoRayquazaScene
	def_special OpenPokenavForTutorial
	def_special ScriptMenu_CreateStartMenuForPokenavTutorial
	def_special CountPlayerTrainerStars
	def_special BufferBattleFrontierTutorMoveName
	def_special CloseBattleFrontierTutorWindow
	def_special ScrollableMultichoice_RedrawPersistentMenu
	def_special ChooseMonForMoveTutor
	def_special ScrollableMultichoice_ClosePersistentMenu
	def_special DoDeoxysRockInteraction
	def_special SetDeoxysRockPalette
	def_special CreateEnemyEventMon
	def_special StartMirageTowerDisintegration
	def_special StartMirageTowerShake
	def_special StartMirageTowerFossilFallAndSink
	def_special GetPCBoxToSendMon
	def_special ShouldShowBoxWasFullMessage
	def_special SetMatchCallRegisteredFlag
	def_special DoDomeConfetti
	def_special CreateAbnormalWeatherEvent
	def_special GetAbnormalWeatherMapNameAndType
	def_special GetMartEmployeeObjectEventId
	def_special SaveForBattleTowerLink
	def_special Unused_SetWeatherSunny
	def_special SetUnlockedPokedexFlags
	def_special IsTrainerRegistered
	def_special ShouldDoBrailleRegicePuzzle
	def_special EnableNationalPokedex
	def_special ScriptMenu_CreateLilycoveSSTidalMultichoice
	def_special GetLilycoveSSTidalSelection
	def_special TurnOnTVScreen
	def_special SetMewAboveGrass
	def_special ShouldDistributeEonTicket
	def_special LinkRetireStatusWithBattleTowerPartner
	def_special BattleTowerReconnectLink
	def_special CallTrainerHillFunction
	def_special Script_DoRayquazaScene @ Listed twice
	def_special LoopWingFlapSE
	def_special DestroyMewEmergingGrassSprite
	def_special ShowBerryCrushRankings
	def_special TryBufferWaldaPhrase
	def_special DoWaldaNamingScreen
	def_special TryGetWallpaperWithWaldaPhrase
	def_special PlayerNotAtTrainerHillEntrance
	def_special GetBattlePyramidHint
	def_special LoadLinkContestPlayerPalettes
	def_special ShowTrainerHillRecords
	def_special PlayerFaceTrainerAfterBattle
	def_special ResetHealLocationFromDewford
	def_special IsLastMonThatKnowsSurf
	def_special CountPartyAliveNonEggMons
	def_special TryPrepareSecondApproachingTrainer
	def_special RemoveRecordsWindow
	def_special CloseDeptStoreElevatorWindow
	def_special TrySetBattleTowerLinkType
	def_special TrySpecialOverworldEvo
	def_special GetNumberSprayStrength
	def_special GetSprayId
	def_special GetLastUsedSprayType
	def_special TrySkyBattle
	def_special VsSeekerResetObjectMovementAfterChargeComplete
	def_special VsSeekerFreezeObjectsAfterChargeComplete
	def_special PlayerHasMulch
	def_special Bag_ChooseMulch
	def_special ObjectEventInteractionApplyMulch
	def_special ObjectEventInteractionPullBerryWeed
	def_special ObjectEventInteractionClearBerryPests
	def_special ObjectEventInteractionBerryHasWeed
	def_special ObjectEventInteractionBerryHasPests
	def_special CanWaterBerryPlot
	def_special Script_GetChosenMonOffensiveEVs
	def_special Script_GetChosenMonDefensiveEVs
	def_special Script_GetChosenMonOffensiveIVs
	def_special Script_GetChosenMonDefensiveIVs
	def_special UseBlankMessageToCancelPokemonPic
	def_special EnterCode
	def_special GetCodeFeedback
	def_special SetHiddenNature
	def_special SetAbility
	def_special CanTeachMoveBoxMon
	def_special ObjectEventInteractionGetApricornTreeData
	def_special ObjectEventInteractionPickApricornTree
	def_special GetFrlgPokedexCount
	def_special HasAllMons
	def_special GetProfOaksRatingMessage
	def_special UpdatePickStateFromSpecialVar8005
	def_special SetFlavorTextFlagFromSpecialVars
	def_special DisableMsgBoxWalkaway
	def_special SetWalkingIntoSignVars
	def_special StartOldManTutorialBattle
	def_special DaisyMassageServices
	def_special GetLeadMonFriendship
	def_special OpenMuseumFossilPic
	def_special CloseMuseumFossilPic
	def_special CapeBrinkGetMoveToTeachLeadPokemon
	def_special HasLearnedAllMovesFromCapeBrinkTutor
	def_special SetSeenMon
	def_special AnimateTeleporterHousing
	def_special AnimateTeleporterCable
	def_special IsThereMonInRoute5Daycare
	def_special PutMonInRoute5Daycare
	def_special GetNumLevelsGainedForRoute5DaycareMon
	def_special TakePokemonFromRoute5Daycare
	def_special GetCostToWithdrawRoute5DaycareMon
	def_special DrawSeagallopDestinationMenu
	def_special GetSelectedSeagallopDestination
	def_special GetSeagallopNumber
	def_special DoSeagallopFerryScene
	def_special IsPlayerLeftOfVermilionSailor
	def_special SetVermilionTrashCans
	def_special DoSSAnneDepartureCutscene
	def_special StartMarowakBattle
	def_special DoesPlayerPartyContainSpecies
	def_special GetMagikarpSizeRecordInfo
	def_special CompareMagikarpSize
	def_special GetHeracrossSizeRecordInfo
	def_special CompareHeracrossSize
	def_special GetRandomSlotMachineId
	def_special HasAllKantoMons
	def_special AnimateElevator
	def_special InitElevatorFloorSelectMenuPos
	def_special CloseElevatorCurrentFloorWindow
	def_special DrawElevatorCurrentFloorWindow
	def_special GetElevatorFloor
	def_special ForcePlayerOntoBike
	def_special Script_IsFanClubMemberFanOfPlayer
	def_special Script_GetNumFansOfPlayerInTrainerFanClub
	def_special Script_BufferFanClubTrainerName
	def_special Script_TryLoseFansFromPlayTimeAfterLinkBattle
	def_special Script_TryLoseFansFromPlayTime
	def_special Script_SetPlayerGotFirstFans
	def_special Script_UpdateTrainerFanClubGameClear
	def_special Script_TryGainNewFanFromCounterFrlg
	def_special IsNationalPokedexEnabled
	def_special SetPostgameFlags
	def_special IsPlayerNotInTrainerTowerLobby
	def_special BrailleCursorToggle
	def_special EnterHallOfFame
	def_special CB2_StartCreditsSequence
	def_special DoPokemonLeagueLightingEffect
	def_special GetStarterPokemon
	def_special SetIcefallCaveCrackedIceMetatiles
	def_special UpdateLoreleiDollCollection
	def_special SampleResortGorgeousMonAndReward
	def_special PlayerPartyContainsSpeciesWithPlayerID
	def_special ShakeScreen
	def_special CallTrainerTowerFunc
	def_special ForcePlayerToStartSurfing
	def_special SeafoamIslandsB4F_CurrentDumpsPlayerOnLand
	def_special UpdateTrainerCardPhotoIcons
	def_special StickerManGetBragFlags
	def_special CheckAddCoins
	def_special DoSlidingPuzzle
	def_special CheckHooh
	def_special CheckAerodactyl
	def_special CheckKabuto
	def_special CheckOmanyte
	def_special CheckTogepi
	def_special CheckCelebi
	def_special HaircutBrother1
	def_special HaircutBrother2
	def_special EnterBugContestMode
	def_special ExitBugContestMode
	def_special TransferBugContestMon
	def_special JudgeBugContestMon
	def_special RemoveSportBalls
	def_special ShowBugContestChosenMon
	def_special SwitchMonAbility
	def_special NameRival
	def_special IsNuzlockeNicknamingActive
	def_special IsRandomMovesActivated
	def_special IsPokecenterChallengeActivated
	def_special IsOneTypeChallengeActive
	def_special CheckRadioStation
	def_special Special_BuenaPasswordShowMultichoice
	def_special Special_BuenaCheckAnswer
	def_special Special_BuenaRollReward
	def_special GetAlolaCatchProgress
	def_special GetGalarCatchProgress
	def_special GetHisuiCatchProgress
	def_special GetPaldeaCatchProgress
	def_special HasAllJohotoMons
	def_special HasAllRegionalMons
	def_special CheckPartyForSpecies
	def_special GetRegionalFormSpecies
	def_special ConvertToRegionalForm
	def_special Special_ViewVoltorbFlip
	def_special Special_MomEnableSaving
	def_special Special_MomDisableSaving
	def_special Special_MomGetBalance
	def_special Special_MomDeposit
	def_special Special_MomWithdraw
	def_special Special_MomIsSavingEnabled
	def_special Special_MomEnsureInitialized
	def_special Special_MomOpenDepositInput
	def_special Special_MomOpenWithdrawInput
    def_special PartyMonHasSkyRibbon
	def_special GivePartyMonSkyRibbon
    def_special PartyMonHasLandRibbon
	def_special GivePartyMonLandRibbon
	def_special PartyMonHasMarineRibbon
	def_special GivePartyMonMarineRibbon
	def_special PartyMonHasChampionRibbon
	def_special GivePartyMonChampionRibbon
	def_special PartyMonHasEarthRibbon
	def_special GivePartyMonEarthRibbon
	def_special PartyMonHasWorldRibbon
	def_special GivePartyMonWorldRibbon
	def_special PartyMonHasArtistRibbon
	def_special GivePartyMonArtistRibbon
	def_special PartyMonHasNationalRibbon
	def_special GivePartyMonNationalRibbon
	def_special GetMaxPartySize
	def_special IsPartyLimitChallengeActive
	@ Hoenn & Seek
	def_special HoennSetupScaledWildBattle
	def_special HoennGetStampCount
	def_special HoennHatchedEggCount @ Hoenn & Seek 2.2.1
	def_special HoennGiveShinyEgg
	def_special HoennMaxFriendshipOfGift
	def_special HoennOWMonCry
	def_special HoennBufferFollower
	def_special HoennSquadFollowerKind
	def_special HoennPushStoneList
	def_special HoennStoneFromIndex
	def_special HoennPushIVList
	def_special HoennMaxIV
	def_special HoennPushAbilityList
	def_special HoennCountOtherAbilities
	def_special HoennBufferAbilitySlot
	def_special HoennSetAbilitySlot
	def_special HoennCheckIV
	@ Hoenn & Seek 2.0 part 2: script helpers (src/hoenn_time.c, src/hoenn_specials.c)
	def_special GetDayOfWeek
	def_special HoennBufferWeekdayName
	def_special HoennLeadIsSpecies
	def_special HoennFindPartySpecies
	def_special HoennGetWeatherCycleStage
	def_special HoennIsSpecialWeatherHere
	def_special HoennIsSpecialWeatherOn
	def_special HoennDebugBufferStatus
	def_special HoennDebugStartClock
	def_special HoennDebugSetWeekday
	def_special HoennDebugSetHour
	def_special HoennDebugNextWeek
	def_special HoennDebugAdvanceWeatherStage
	def_special HoennDebugReloadMap
	def_special HoennIsItWeekday
	def_special HoennIsItNightWeekday
	def_special HoennNightWeekday
	def_special HoennSetWeekdayFromChoice
	def_special HoennPlayerIsRushing
	def_special HoennTuneWildMon
	def_special HoennTuneWildMonSlot
	def_special HoennSetupScaledWildDouble
	def_special HoennOrchardBerry
	def_special HoennAbsolState
	def_special HoennWakeAbsol
	def_special HoennAbsolIsOut
	def_special HoennSandChimePlace
	def_special HoennCipherIsOpen
	def_special HoennCipherDrawRoom
	def_special HoennCipherTonightWord
	def_special HoennCipherNoteWord
	def_special HoennCipherWordCount
	@ Hoenn & Seek 2.0, builder lane A (parts 27b+): lane A's specials go here
	def_special HoennGlyphRingShows
	def_special HoennGlyphRingPrepare
	def_special HoennGlyphSetupBattle
	def_special HoennGlyphTakeFragment
	def_special HoennCipherFragmentCount
	def_special HoennSanctumLetter
	def_special HoennAmpharosRunDir
	def_special HoennAmpharosSaveReturn
	def_special HoennAmpharosReturn
	def_special HoennAmpharosToLighthouse
	def_special HoennAmpharosHidePlayer
	def_special HoennHasAnyBerry
	@ part 35b (src/hoenn_johto_legends.c)
	def_special HoennEusineState
	def_special HoennHoOhClue
	def_special HoennForestSoilState
	def_special HoennForestSoilPlant
	def_special HoennForestSoilTake
	def_special HoennForestOfferings
	def_special HoennLugiaCameoPrepare
	def_special HoennWishCount
	def_special HoennDeoxysSignalNight
	@ (end of lane A's specials)

	@ Hoenn & Seek 2.0, builder lane B (parts 31b+): lane B's specials go here
	def_special HoennBirdRoostState
	def_special HoennBirdLand
	def_special HoennBirdBattleEnded
	def_special HoennSetupProgressWildBattle
	def_special HoennOnixHoleTonight
	def_special HoennDrawOnixHole
	def_special HoennOnixHoleExit
	def_special HoennDrawBurrowHole
	def_special HoennDrawBurrowRubble
	def_special HoennBurrowPrepare
	def_special HoennBurrowDig
	def_special HoennStampedeReset
	def_special HoennStartStampede
	def_special HoennStampedeBreed
	def_special HoennTuneLeadBull
	def_special HoennLeadBullBattleEnded
	def_special HoennStartScriptedSafariBattle
	def_special HoennSafariBallsLeft
	def_special HoennLegendState
	def_special HoennLegendBattleEnded
	def_special HoennEnigmaShardCount
	def_special HoennJournalPageCount
	def_special HoennMewtwoCameoDue
	def_special HoennMewtwoState
	def_special HoennMewtwoBattleEnded
	def_special HoennSeaMapPieceCount
	def_special HoennMewBlurState
	@ (end of lane B's specials)

	@ Hoenn & Seek 2.1, shared (2.1-02 on)
	def_special HoennScaledAceForScript
	def_special HoennToggleBaseEntranceAt @ 2.3 P2a (src/secret_base.c)
	@ (end of 2.1's shared specials)

	@ Hoenn & Seek 2.1, builder lane A: lane A's 2.1 specials go here
	def_special HoennJournalPageDone @ 2.1-06
	def_special HoennSwarmBufferNames @ 2.1-07
	def_special HoennPlantBerryInSoil @ 2.1-07
	def_special HoennSilverTierForScript @ 2.1-08
	def_special HoennSilverStarterForScript @ 2.1-09
	def_special HoennFriendTalkState @ 2.1-12/14
	def_special HoennFriendBattleEnded
	def_special HoennFriendHasNameLine
	def_special HoennFriendHardUnlocked
	def_special HoennFriendSetHard
	def_special HoennFriendTypeReaction
	def_special HoennNeighborStage @ 2.1-15
	def_special HoennNeighborTownArm @ 2.1-16
	def_special HoennLoadNeighborMarill
	def_special HoennStartNeighborDemo
	def_special HoennEndNeighborDemo
	def_special HoennOrganizeBoxes @ 2.1-32
	def_special HoennDanState @ 2.1-31
	def_special HoennDanPartDone
	def_special HoennDanFinishedCount
	def_special HoennDanPushEpisodes
	def_special HoennDanReplayNext
	def_special HoennWallpaperTakeNews @ 2.1-33
	def_special HoennEvTrainingState @ strength mediums (hoenn_ev_editor.c)
	def_special HoennEvPushStatList
	def_special HoennEvStatState
	def_special HoennEvMove
	def_special HoennEvClear
	def_special HoennTutorClear
	def_special HoennIsBugContestDay @ 2.1.3 (hoenn_time.c)
	@ (end of 2.1 lane A's specials)

	@ Hoenn & Seek 2.1, builder lane B: lane B's 2.1 specials go here
	def_special HoennTeleportGo
	def_special HoennChainStepReady @ 2.1-21
	def_special HoennChainStepDone
	def_special HoennRyanMet @ 2.1-30
	@ (end of 2.1 lane B's specials)

	@ Hoenn & Seek 2.2 (Pangea), shared (2.2-01 on)
	def_special HoennPangeaVisitedCount @ 2.2-01
	@ (end of 2.2's shared specials)

	@ Hoenn & Seek 2.2, builder lane A: lane A's 2.2 specials go here
	def_special HoennPangeaHeartGate @ 2.2-22
	def_special HoennPangeaUnlockState @ 2.2-11
	def_special HoennPangeaDebugUnlock @ 2.2-11
	def_special HoennPangeaRollCredits @ 2.2-30
	def_special HoennPangeaCelebiFollows @ 2.2-40
	@ (end of 2.2 lane A's specials)

	@ Hoenn & Seek 2.2, builder lane B: lane B's 2.2 specials go here
	def_special HoennPangeaIsNight @ 2.2-38
	def_special HoennPangeaFlipTime @ 2.2-38
	@ (end of 2.2 lane B's specials)

	@ Hoenn & Seek: runs that limit catching (hoenn_catch_limits.c)
	def_special HoennCatchLimited
	def_special HoennSpeciesOutOfReach

	@ Hoenn & Seek 2.3 P6: festival days (hoenn_festivals.c)
	def_special HoennFestivalOn
	def_special HoennFestivalLanternGift
	def_special HoennFestivalDanceFriendship
	@ Hoenn & Seek 2.3 P16: unique Pokémon come back (hoenn_respawn.c)
	def_special HoennRespawnBattleEnded

	@ Hoenn & Seek 2.3 P11: OFFICER JENNY (hoenn_jenny.c)
	def_special HoennJennyState
	def_special HoennJennyBriefed
	def_special HoennJennyLeadDone
	def_special HoennJennyReward
	def_special HoennJennySolve
	def_special HoennJennyLeave
	def_special HoennJennyLeadLeave
	def_special HoennJennyFinale
	def_special HoennJennyFinaleOwed
	def_special HoennJennyCallBegin
	def_special HoennJennySparTeam @ P11d (hoenn_jenny_patrol.c)

	@ Hoenn & Seek 2.3 P17: the S.S. TIDAL's weekend cruise (hoenn_cruise.c)
	def_special HoennCruiseIsSailingDay
	def_special HoennCruiseBegin
	def_special HoennCruiseBoard
	def_special HoennCruiseDisembark
	def_special HoennCruiseTripState
	def_special HoennCruiseNap
	def_special HoennCruiseShotSetup
	def_special HoennCruiseSail
	def_special HoennCruiseNextShot
	def_special HoennCruiseArrive

	@ Hoenn & Seek 2.3: the classic Safari Zones (hoenn_safari_classic.c)
	def_special HoennSafariBaobaAreaName
	def_special HoennSafariBaobaCheck
	def_special HoennDittoShowFace          @ 2.3 K19 (src/hoenn_stories.c)
	def_special HoennDittoFacesSeen
	def_special HoennSchoolsAllBeaten       @ 2.3 K22
	def_special HoennStoryIsNight           @ 2.3 K18
	def_special HoennCyclingGate            @ 2.3 K21
	def_special HoennCyclingStart           @ 2.3 K21
	def_special HoennCyclingBufferTarget    @ 2.3 K21
	def_special HoennCyclingFinish          @ 2.3 K21
	def_special HoennLeadStaysAwake         @ 2.3 K16
	def_special HoennCinnabarStages         @ 2.3 K4
	def_special HoennSetupArmoredMewtwo     @ 2.3 K5
	def_special HoennMewtwoInParty          @ 2.3 K5: your own MEWTWO is in the party
	def_special HoennFlashObjectWhite       @ 2.3 K5: an object flashes white (the armor falls off)
	def_special HoennGardenSign             @ 2.3 K34
	def_special HoennGardenSeed
	def_special HoennGardenCounts
	def_special HoennCeladonGarden
	def_special HoennKogaSlide
	def_special HoennKogaStudyOnLoad
	def_special HoennKogaPieces
	def_special HoennFamilyAdopt            @ 2.3 K8
	def_special HoennStoryGiftLevel         @ 2.3 K9

	@ Hoenn & Seek 2.3: the Hoenn stories (src/hoenn_stories_hoenn.c)
	def_special HoennPagesFound             @ H24
	def_special HoennTwinsRaceWinner        @ H25
	def_special HoennGiveRecipePokeblocks   @ H26
	def_special HoennShroomishFacingIn      @ H29
	def_special HoennLeadWeakToStudent      @ H31
	def_special HoennTrendStart             @ H35
	def_special HoennTrendTurn              @ H35
	def_special HoennPowerPanelsDone        @ H40
	def_special HoennFeudRecordLead         @ K27, Hoenn end
	def_special HoennFeudSameMon            @ K27, for the Kanto end
	def_special HoennRydelBufferBoard       @ H41
	def_special HoennRydelWeeklyItem        @ H41
	def_special HoennRydelJudge             @ H41
	def_special HoennBardTownHasWord        @ H42
	def_special HoennBardSetWord            @ H42
	def_special HoennBardWordCount          @ H42
	def_special HoennBardBufferVerse        @ H42
	def_special HoennVolbeatShowPrepare     @ H43
	def_special HoennVolbeatShowRole        @ H43
	def_special HoennVolbeatShowIsOn        @ H43
	def_special HoennIsCableCarClosed       @ H46
	def_special HoennKecleonShopReveal      @ H54
	def_special HoennBogReadings            @ H56
	def_special HoennCastformRock           @ H57
	def_special HoennPostCheckLate          @ H58
	def_special HoennPostDeliver            @ H58
	def_special HoennPostLettersLeft        @ H58
	def_special HoennPostCanStart           @ H58
	def_special HoennPortraitBufferLead     @ H60
	def_special HoennPortraitPaint
	def_special HoennPortraitState
	def_special HoennPortraitPoster
	def_special HoennPortraitShow
	def_special HoennForgeryWatch           @ H61
	def_special HoennE4OpenHouse            @ H68
	def_special Mom_BufferGiftList          @ Mom's mixed gifts (Dec 14)
	def_special HoennGoldenrodTakeoverForScript @ polish playthrough: WHITNEY waits out ROCKET
	def_special HoennTradedMonShow           @ Dec 16: traded-away Pokémon (hoenn_trade_memory.c)
	def_special HoennTradedMonTalk
	def_special HoennTradeFollowerIsHome
	def_special HoennVsSeekerBufferRoute     @ 2.3: the Vs. Seeker, part 2 (hoenn_vs_seeker.c)
	def_special HoennErrandState             @ Dec 19: errand engine (hoenn_errands.c)
	def_special HoennErrandGlitchName
	def_special HoennErrandWarmEgg
	def_special HoennGreenNoteCount           @ Dec 20: GREEN, part A (hoenn_green.c)
	def_special HoennVisitorTalkState         @ Dec 20: the Sinnoh visitors (hoenn_visitors.c)
	def_special HoennVisitorBattleEnded
	def_special HoennVisitorSetBeaten
	def_special HoennVisitorDuoReady
	def_special HoennBarryRegionWon            @ Dec 21: BARRY (hoenn_barry.c)
	def_special HoennBarrySetBeaten
	def_special HoennBarryBufferBadges
	def_special HoennBarryRegionsBeaten
	def_special HoennRowanLabState            @ Dec 21: PROF. ROWAN, LUCAS, DAWN (hoenn_rowan.c)
	def_special HoennRowanTourState
	def_special HoennLucasTestWon
	def_special HoennLucasShowMe
	def_special HoennLucasShowDone
	def_special HoennRowanGiftDone
	def_special HoennRowanLabsDone
	def_special HoennCharonBattleWon           @ Dec 21: LOOKER and CHARON (hoenn_looker.c)
	def_special HoennSinnohExtraState         @ Dec 21: PAUL + REGGIE, ZOEY, RILEY (hoenn_sinnoh_extras.c)
	def_special HoennSinnohExtraBattleEnded
	def_special HoennRileyAuraRead
	def_special HoennLeaveOffScreen           @ Dec 22 event review: walk, run or fly off screen (hoenn_jenny.c)
	def_special HasEnoughMonsForTrainerDouble @ Dec 23: PARTY LIMIT 1 and double battles (script_pokemon_util.c)
	def_special HoennFollowerKin              @ Dec 23: your starter meets its family (hoenn_starter_family.c)
	def_special HoennStarterFamilyDue
	def_special HoennFollowerStepsUp
	def_special HoennFamilyWalkUp
	def_special HoennFamilyWalkHome
	def_special HoennMewtwoWatches            @ Dec 23: MEWTWO senses MEW (hoenn_mew_sense.c)
	def_special HoennMewtwoStepsAfter
	def_special HoennLucasEvoLimited          @ Dec 23: EVO LIMIT and LUCAS (hoenn_rowan.c)
	def_special HoennBrineySail               @ Dec 23: the sea stories, H10-H17 (hoenn_stories_sea.c)
	def_special HoennSeaMapOnLoad
	def_special HoennRaftsHome
	def_special HoennNotesFound
	def_special HoennCratesFound
	def_special HoennDerbyTarget
	def_special HoennDerbyJudge
	def_special HoennWallyWalkStart           @ 2.3 H18-H23 (hoenn_stories_wally.c), down to HoennLaunchSmoke
	def_special HoennPlaceWhereFollowerIs
	def_special HoennSpringLightIsRight
	def_special HoennTakePokeblock
	def_special HoennGiveGullPokeblock
	def_special HoennHasAnyRod
	def_special HoennPartyCanSplash
	def_special HoennLaunchIsToday
	def_special HoennLaunchBegun
	def_special HoennLaunchSmoke
	def_special HoennWallyWeeklyPrize
	def_special HoennPastForestShowTextBox   @ ... its text on the white screen (hoenn_past_forest.c)
	def_special HoennLightsRestore            @ Dec 23: the forest of the past (hoenn_lights.c)
	def_special HoennRescueState              @ Dec 23: H70-H75 (hoenn_stories_teams.c)
	def_special HoennRescueCall
	def_special HoennRescueStart
	def_special HoennRescueSolved
	def_special HoennRescueReward
	def_special HoennRescuePaid
	def_special HoennCoreSamples
	def_special HoennJobsSettled
	def_special HoennTeamsOrbsRunning
	def_special HoennScoopTheme             @ Dec 23: Hoenn stories H1-H9 (hoenn_stories_h1_h9.c)
	def_special HoennScoopPushLeads
	def_special HoennScoopAssign
	def_special HoennScoopLead
	def_special HoennScoopReward
	def_special HoennScoopAir
	def_special HoennScoopOnTV
	def_special HoennScoopAnswer
	def_special HoennScoopRoadPair
	def_special HoennSeedCount
	def_special HoennSeedTake
	def_special HoennGardenWatered
	def_special HoennGardenDays
	def_special HoennGardenDayDone
	def_special HoennRareBerry
	def_special HoennFossilPicked
	def_special HoennFossilOther
	def_special HoennScoutsPassed
	def_special HoennScoutIsPassed
	def_special HoennScoutPass
	def_special HoennScoutOnlyMon
	def_special HoennScoutOnlyMonDone
	def_special HoennScoutFifty
	def_special HoennScoutFiftyDone
	def_special HoennScoutAllLocal
	def_special HoennScoutNobodyFell
	def_special HoennDigVentsStart            @ H69 (hoenn_stories_orbs.c)
	def_special HoennSkyLight                 @ RAYQUAZA's story (hoenn_stories_sky.c)
	def_special HoennTempleDoorOpen           @ H76 (hoenn_stories_temple.c)
