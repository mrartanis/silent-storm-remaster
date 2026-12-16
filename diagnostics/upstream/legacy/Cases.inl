// Registrations of the historical scenarios declared in the legacy/*.inl files.
namespace UpstreamTests
{
S2_TEST(LegacyDirectionalAmbient) { LegacyDirectionalAmbient(); }
S2_TEST(ConvenienceTooltipUI, Game()) { ConvenienceTooltipUI(t.Database(),t.Resources()); }
S2_TEST(ConvenienceMissionClock, Game()) { ConvenienceMissionClock(t.Database(),t.Resources()); }
S2_TEST(ObjectivesLegacyRows) { ObjectivesRowCompatibility(); }
S2_TEST(ConvenienceDefaultsInput) { ConvenienceDefaultsAndInput(); }
S2_TEST(WeaponComparisonState, Game()) { WeaponComparisonState(t.Database(),t.Resources()); }
S2_TEST(ConvenienceSettingsUI, Game().UserProfile().HeadlessAudio().Serial()) { ConvenienceSettingsUI(t.Database(),t.Resources()); }
S2_TEST(DefaultMeleeLifetime, Database()) { DefaultMeleeLifetime(t.Database()); }
S2_TEST(ObjectivesValueRoundTrip, Database()) { ObjectivesValueRoundTrip(t.Database()); }
S2_TEST_CASES(NativeKnifeSolver, 0, 4, Game().InGameDirectory().UserProfile().HeadlessAudio().Label("extended").Timeout(120))
{
    NativeKnifeLaunchTarget(t.Database(),t.Resources(),t.Case(),true);
}
S2_TEST_CASES(NativeKnifeFlightIntent, 0, 4, Game().InGameDirectory().UserProfile().HeadlessAudio().Label("extended").Timeout(120))
{
    NativeKnifeFlightIntent(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeKnifeFrame, 0, 1, Game().InGameDirectory().UserProfile().HeadlessAudio().Label("extended").Timeout(120))
{
    NativeKnifeDoorFrame(t.Database(),t.Resources(),t.Case());
}
S2_TEST(UpstreamHeardIconAnchorHeight, Game()) { EnemyIconVisibility(t.Database(),t.Resources(),true); }
S2_TEST(UpstreamOwnedMenuSoundPump, Game().HeadlessAudio().Label("native-audio")) { OwnedMenuSoundPump(t.Database(),t.Resources()); }
S2_TEST(UpstreamMissingUISoundFallback, Game().HeadlessAudio()) { MissingUISoundFallback(t.Database(),t.Resources()); }
S2_TEST(UpstreamSelectedAttackTargetRejection, Game()) { SelectedAttackTargetRejection(t.Database(),t.Resources()); }
S2_TEST(UpstreamMeleeCurrentPoseCaption, Game()) { MeleeReachCaption(t.Database(),t.Resources()); }
S2_TEST(UpstreamCancelledInventoryHiddenItemPose, Game()) { CancelledInventoryHiddenItemPose(t.Database(),t.Resources()); }
S2_TEST(UpstreamInitialHiddenItemPose, Game()) { CancelledInventoryHiddenItemPose(t.Database(),t.Resources(),true); }
S2_TEST(UpstreamCancelledEquipmentHiddenItemPose, Game()) { CancelledInventoryHiddenItemPose(t.Database(),t.Resources(),2); }
S2_TEST(UpstreamSpentMedkitPoseCleanup, Game()) { SpentMedkitPoseCleanup(t.Database(),t.Resources()); }
S2_TEST(UpstreamSpentPicklockPoseCleanup, Game()) { SpentPicklockPoseCleanup(t.Database(),t.Resources()); }
S2_TEST(UpstreamObjectShotLifetimePocket, Game().InGameDirectory().Timeout(90)) { NativeObjectShot(t.Database(),t.Resources(),9); }
S2_TEST(UpstreamObjectShotLifetimeRestoredPocket, Game().InGameDirectory().Timeout(90)) { NativeObjectShot(t.Database(),t.Resources(),10); }
S2_TEST(UpstreamObjectPreparationStatus, Game().InGameDirectory().Timeout(90)) { NativeObjectShot(t.Database(),t.Resources(),7); }
S2_TEST(UpstreamObjectPreparationHolstered, Game().InGameDirectory().Timeout(90)) { NativeObjectShot(t.Database(),t.Resources(),8); }
S2_TEST(UpstreamObjectShotIdentity, Game().InGameDirectory().Timeout(90)) { NativeObjectShot(t.Database(),t.Resources(),0); }
S2_TEST(UpstreamObjectShotExtraAP, Game().InGameDirectory().Timeout(90)) { NativeObjectShot(t.Database(),t.Resources(),1); }
S2_TEST(UpstreamObjectShotSavedTarget, Game().InGameDirectory().Timeout(90)) { NativeObjectShot(t.Database(),t.Resources(),2); }
S2_TEST(UpstreamObjectShotPointControl, Game().InGameDirectory().Timeout(90)) { NativeObjectShot(t.Database(),t.Resources(),3); }
S2_TEST(UpstreamObjectShotMissingTarget, Game().InGameDirectory().Timeout(90)) { NativeObjectShot(t.Database(),t.Resources(),4); }
S2_TEST(UpstreamObjectShotIgnoreTarget, Game().InGameDirectory().Timeout(90)) { NativeObjectShot(t.Database(),t.Resources(),5); }
S2_TEST(UpstreamObjectShotReload, Game().InGameDirectory().Timeout(90)) { NativeObjectShot(t.Database(),t.Resources(),6); }
S2_TEST(UpstreamMineLateReachNear, Game().InGameDirectory().Timeout(60)) { MineLateReach(t.Database(),t.Resources(),0); }
S2_TEST(UpstreamMineLateReachBoundary, Game().InGameDirectory().Timeout(60)) { MineLateReach(t.Database(),t.Resources(),1); }
S2_TEST(UpstreamMineLateReachFar, Game().InGameDirectory().Timeout(60)) { MineLateReach(t.Database(),t.Resources(),2); }
S2_TEST(UpstreamMineLateReachMissingTool, Game().InGameDirectory().Timeout(60)) { MineLateReach(t.Database(),t.Resources(),3); }
S2_TEST(UpstreamMineLateReachUnknown, Game().InGameDirectory().Timeout(60)) { MineLateReach(t.Database(),t.Resources(),4); }
S2_TEST(UpstreamMineLateReachMissingTarget, Game().InGameDirectory().Timeout(60)) { MineLateReach(t.Database(),t.Resources(),5); }
S2_TEST(UpstreamMineLateReachIgnoreTarget, Game().InGameDirectory().Timeout(60)) { MineLateReach(t.Database(),t.Resources(),6); }
S2_TEST(UpstreamMineLateReachRelocated, Game().InGameDirectory().Timeout(60)) { MineLateReach(t.Database(),t.Resources(),7); }
S2_TEST(UpstreamMineApproachStatusOffGrid, Game().InGameDirectory().Timeout(60)) { MineApproachStatus(t.Database(),t.Resources(),0); }
S2_TEST(UpstreamMineApproachStatusReachable, Game().InGameDirectory().Timeout(60)) { MineApproachStatus(t.Database(),t.Resources(),1); }
S2_TEST(UpstreamMineApproachStatusMissingTarget, Game().InGameDirectory().Timeout(60)) { MineApproachStatus(t.Database(),t.Resources(),2); }
S2_TEST(UpstreamMineApproachStatusUnsupported, Game().InGameDirectory().Timeout(60)) { MineApproachStatus(t.Database(),t.Resources(),3); }
S2_TEST(UpstreamMinePlacementSuccessorHandoff, Game()) { MinePlacementSuccessorHandoff(t.Database(),t.Resources()); }
S2_TEST(UpstreamTrapPlacementSuccessorHandoff, Game()) { TrapPlacementSuccessorHandoff(t.Database(),t.Resources()); }
S2_TEST(UpstreamEngineerTrapPlacementSuccessorHandoff, Game()) { TrapPlacementSuccessorHandoff(t.Database(),t.Resources(),true); }
S2_TEST(UpstreamThrownKnifeSuccessorHandoff, Game()) { ThrownKnifeSuccessorHandoff(t.Database(),t.Resources()); }
S2_TEST(UpstreamThrownKnifeFeedback, Game()) { ThrownKnifeSuccessorHandoff(t.Database(),t.Resources(),true); }
S2_TEST(UpstreamRestoredGrenadeThrow, Game()) { RestoredGrenadeThrow(t.Database(),t.Resources()); }
S2_TEST(UpstreamRestoredEngineerGrenadeThrow, Game()) { RestoredGrenadeThrow(t.Database(),t.Resources(),true); }
S2_TEST(UpstreamGrenadeSuccessorHandoff, Game()) { GrenadeSuccessorHandoff(t.Database(),t.Resources()); }
S2_TEST(UpstreamEngineerGrenadeSuccessorHandoff, Game()) { GrenadeSuccessorHandoff(t.Database(),t.Resources(),true); }
S2_TEST(UpstreamDefaultItemDetachment, Game()) { DefaultItemDetachment(t.Database(),t.Resources()); }
S2_TEST(UpstreamUnitHitRollEqualityLog, Game()) { HitRollEqualityLog(t.Database(),t.Resources(),false); }
S2_TEST(UpstreamTileHitRollEqualityLog, Game()) { HitRollEqualityLog(t.Database(),t.Resources(),true); }
S2_TEST_CASES(NativeRecruitmentIdle, 0, 3, Game().UserProfile().HeadlessAudio().Label("extended").Label("native-display").Timeout(120))
{
    NativeRecruitmentIdle(t.Database(),t.Resources(),t.Case());
}
S2_TEST(UpstreamDeadHeadIdle, Game()) { DownedHeadIdle(t.Database(),t.Resources(),true); }
S2_TEST(UpstreamUnconsciousHeadIdle, Game()) { DownedHeadIdle(t.Database(),t.Resources(),false); }
S2_TEST(InventoryDollRebuildsOnlyOnChange, Game()) { InventoryDollRebuilds(t.Database(),t.Resources()); }
S2_TEST(UpstreamActiveDoorHullLookup, Game()) { ActiveDoorHullLookup(t.Database(),t.Resources()); }
S2_TEST(UpstreamProjectiveRayUnprojection) { ProjectiveRayUnprojection(); }
S2_TEST(UpstreamShootingTorsoTurnLimit, Game()) { ShootingTorsoTurnLimit(t.Database(),t.Resources()); }
S2_TEST(UpstreamGrenadeThrowAnimationRefresh, Game()) { GrenadeThrowAnimationRefresh(t.Database(),t.Resources()); }
S2_TEST(UpstreamInvalidatedGrenadeTrajectory, Game()) { InvalidatedGrenadeTrajectory(t.Database(),t.Resources()); }
S2_TEST(UpstreamGrenadeCompletionVisibility, Game()) { GrenadeCompletionVisibility(t.Database(),t.Resources()); }
S2_TEST(UpstreamUnavailableAttackShortcut) { UnavailableAttackShortcut(); }
S2_TEST(UpstreamSharedActionShortcutPriority) { SharedActionShortcutPriority(); }
S2_TEST(UpstreamHideShortcutEligibility) { HideShortcutEligibility(); }
S2_TEST(UpstreamNonAttackTileOrders, Game()) { EquippedToolActionAvailability(t.Database(),t.Resources(),true); }
S2_TEST(UpstreamEquippedToolActionAvailability, Game()) { EquippedToolActionAvailability(t.Database(),t.Resources()); }
S2_TEST(UpstreamAssignedLevelExperience, Database()) { AssignedLevelExperience(t.Database()); }
S2_TEST(UpstreamActionSkillAcknowledgment, Database()) { ActionSkillAcknowledgment(t.Database()); }
S2_TEST(UpstreamInterruptSkillAcknowledgment, Database()) { ActionSkillAcknowledgment(t.Database(),true); }
S2_TEST(UpstreamSnipeSkillAcknowledgment, Database()) { SnipeSkillAcknowledgment(t.Database()); }
S2_TEST(UpstreamVitalitySkillAcknowledgment, Database()) { VitalitySkillAcknowledgment(t.Database()); }
S2_TEST(UpstreamPersonaFullDisplayName, Database()) { PersonaFullDisplayName(t.Database()); }
S2_TEST(UpstreamCharacterPanelFullName, Game()) { CharacterPanelFullName(t.Database(),t.Resources()); }
S2_TEST(UpstreamTemporaryGroups) { TemporaryGroups(); }
S2_TEST(UpstreamScrollInitialization) { ScrollInitialization(); }
S2_TEST(UpstreamAttackLocation) { AttackLocationRefresh(); }
S2_TEST(NativeBindInitialization) { BindInitialization(); }
S2_TEST(UpstreamFlyingRestoration) { FlyingRestoration(); }
S2_TEST(UpstreamSnipingAim) { SnipingAim(); }
S2_TEST(UpstreamGeometryUnusedVertices) { GeometryUnusedVertices(false); }
S2_TEST(UpstreamGeometryUnusedVerticesWeighted) { GeometryUnusedVertices(true); }
S2_TEST(UpstreamDecalRebuild) { DecalRebuild(); }
S2_TEST(UpstreamLightmappedDecalEligibility) { LightmappedDecalEligibility(); }
S2_TEST(UpstreamDecalAuthoredOffset) { DecalSurfaceOffset(false); }
S2_TEST(UpstreamDecalImpactLayer) { DecalSurfaceOffset(true); }
S2_TEST(UpstreamMemoryMeshDecalProjection) { MemoryMeshDecalProjection(); }
S2_TEST(UpstreamDecalProjection) { DecalProjection(); }
S2_TEST(UpstreamEmptyModelFallback, Database()) { EmptyModelFallback(t.Database()); }
S2_TEST(UpstreamPartialReferenceImport, Database()) { PartialReferenceImport(t.Database()); }
S2_TEST(UpstreamPermanentClueSingleMap) { PermanentClueSingleMap(); }
S2_TEST(UpstreamDeferredClickWorld) { DeferredClickWorld(); }
S2_TEST(UpstreamPointLightWithoutScene) { PointLightWithoutScene(); }
S2_TEST(UpstreamDynamicAmbientFallback) { DynamicAmbientFallback(); }
S2_TEST(UpstreamCorpseBackpackDrop, Game().InGameDirectory().Timeout(60)) { CorpseBackpackDrop(t.Database(), t.Resources()); }
S2_TEST(UpstreamScriptedDialoguePriority, Game().InGameDirectory().Timeout(60)) { ScriptedDialoguePriority(t.Database(), t.Resources()); }
S2_TEST(UpstreamPointLightSaveLayout) { PointLightSaveLayout(); }
S2_TEST(UpstreamLegacyPointLightSaveLayout) { PointLightSaveLayout(true); }
S2_TEST(UpstreamPointLightShadowFlag) { PointLightShadowFlag(); }
S2_TEST(UpstreamGlobalPointLightShadowFlag) { GlobalPointLightShadowFlag(); }
S2_TEST(UpstreamPointLightRadiance) { PointLightRadiance(); }
S2_TEST(UpstreamTinyPointLightCache) { TinyPointLightCache(); }
S2_TEST(UpstreamInactiveAnimatedLight) { AnimatedPointLightGuard(true); }
S2_TEST(UpstreamTinyAnimatedLight) { AnimatedPointLightGuard(false); }
S2_TEST(UpstreamFreshAmbientGraph) { FreshAmbientGraph(); }
S2_TEST(UpstreamCompressedSaveWriting, Spec().UserProfile()) { CompressedSaveWriting(); }
S2_TEST(UpstreamSaveSuccessFeedback, Database().InGameDirectory().UserProfile().Timeout(60)) { SaveSuccessFeedback(t.Database()); }
S2_TEST(UpstreamEncodedSaveCommand, Database().InGameDirectory().UserProfile().Timeout(60)) { SaveSuccessFeedback(t.Database(),true); }
S2_TEST(UpstreamLoadSuccessFeedback, Game().InGameDirectory().UserProfile().Timeout(60)) { LoadSuccessFeedback(t.Database(),t.Resources()); }
S2_TEST(UpstreamEncodedLoadCommand, Game().InGameDirectory().UserProfile().Timeout(60)) { LoadSuccessFeedback(t.Database(),t.Resources(),true); }
S2_TEST(UpstreamZoneSnapshotExcludesHUD, Game().InGameDirectory().UserProfile().Timeout(60)) { ZoneSnapshotExcludesHUD(t.Database(),t.Resources()); }
S2_TEST(UpstreamWindowInterfacePropagation) { WindowInterfacePropagation(); }
S2_TEST_CASES(NativeVisionDestination, 0, 6, Game().InGameDirectory().Label("extended").Timeout(120))
{
    VisionDestinationVoxel(t.Database(),t.Resources(),t.Case());
}
S2_TEST(NativePointVisionCacheGeometry, Game().InGameDirectory().Label("extended").Timeout(120))
{
    PointVisionCaching(2,t.Database(),t.Resources());
}
S2_TEST(UpstreamPointVisionCache0) { PointVisionCaching(0, nullptr, nullptr); }
S2_TEST(UpstreamPointVisionCache1) { PointVisionCaching(1, nullptr, nullptr); }
S2_TEST(NativeVisionVoxelGeometry, Game().InGameDirectory().Label("extended").Timeout(15)) { VisionVoxelQuery(1,t.Database(),t.Resources()); }
S2_TEST(UpstreamVisionVoxelBoundary, Spec().Timeout(15)) { VisionVoxelQuery(0, nullptr, nullptr); }
S2_TEST_CASES(UpstreamScriptMiscWeakCleanup, 0, 3) { ScriptMiscWeakCleanup(t.Case()); }
S2_TEST_CASES(UpstreamWindowActivationFlags, 0, 5) { WindowActivationFlags(t.Case()); }
S2_TEST(UpstreamWindowChildRegistration) { WindowChildRegistration(); }
S2_TEST_CASES(UpstreamLuaImplicitEnd, 0, 3) { LuaImplicitEndYield(t.Case()); }
S2_TEST(UpstreamLuaArgumentState) { LuaArgumentState(); }
S2_TEST(UpstreamWorldlessUIScript) { WorldlessUIScript(); }
S2_TEST(UpstreamLuaWindowUserdata) { LuaWindowUserdata(); }
S2_TEST(UpstreamLuaWindowSetterStack) { LuaWindowSetterStack(); }
S2_TEST(UpstreamLuaWindowStateContext) { LuaWindowStateContext(); }
S2_TEST(UpstreamWindowMessageCallbacks) { WindowMessageCallbacks(); }
S2_TEST(UpstreamWindowCallbackLifetime) { WindowCallbackLifetime(); }
S2_TEST(UpstreamWindowLazyUpdate) { WindowLazyUpdate(); }
S2_TEST(UpstreamComboPopupClipping) { ComboPopupClipping(); }
S2_TEST(UpstreamComboPopupItemWidth) { ComboPopupClipping(true); }
S2_TEST(UpstreamChapterClueHeading, Game().InGameDirectory()) { ChapterTeamMarkerToolTip(t.Database(),t.Resources(),3); }
S2_TEST(UpstreamMedalCursorVisible, Game().InGameDirectory()) { MedalCursorVisible(t.Database(),t.Resources()); }
S2_TEST(NativeChapterMedalScreenshot, Game().InGameDirectory().Label("extended").Label("native-display"))
{
    ChapterMedalScreenshot(t.Database(),t.Resources());
}
S2_TEST(NativeMedalPanelCaption, Game().InGameDirectory().UserProfile().Label("extended").Label("native-display"))
{
    MedalPanelCaption(t.Database(),t.Resources());
}
S2_TEST(NativeMedalPreviewCamera, Game().InGameDirectory().UserProfile().Label("extended").Label("native-display"))
{
    MedalPanelCaption(t.Database(),t.Resources(),true);
}
S2_TEST(UpstreamWindowNestedWakeup) { WindowNestedWakeup(); }
S2_TEST(UpstreamWindowTemplateScript, Database().InGameDirectory().Timeout(60)) { WindowTemplateScript(t.Database()); }
S2_TEST(UpstreamConsoleVisibilityToggle) { ConsoleVisibilityToggle(); }
S2_TEST(UpstreamScriptAIActivation, Game().InGameDirectory().Timeout(60)) { ScriptAIActivation(t.Database(), t.Resources()); }
S2_TEST(UpstreamAISnapshotActive, Game().InGameDirectory().Timeout(60)) { AICombatSnapshot(t.Database(), t.Resources(), 0); }
S2_TEST(UpstreamAISnapshotUnconscious, Game().InGameDirectory().Timeout(60)) { AICombatSnapshot(t.Database(), t.Resources(), 1); }
S2_TEST(UpstreamAISnapshotDead, Game().InGameDirectory().Timeout(60)) { AICombatSnapshot(t.Database(), t.Resources(), 2); }
S2_TEST(UpstreamAISnapshotCounters, Game().InGameDirectory().Timeout(60)) { AICombatSnapshot(t.Database(), t.Resources(), 3); }
S2_TEST(UpstreamAISnapshotContacts, Game().InGameDirectory().Timeout(60)) { AICombatSnapshot(t.Database(), t.Resources(), 4); }
S2_TEST(UpstreamAISnapshotHuman, Game().InGameDirectory().Timeout(60)) { AICombatSnapshot(t.Database(), t.Resources(), 5); }
S2_TEST(UpstreamAIReactionGuardSuspect, Game().InGameDirectory().Timeout(60)) { AIReactionContactDelivery(t.Database(), t.Resources(), 0); }
S2_TEST(UpstreamAIReactionGuardAlly, Game().InGameDirectory().Timeout(60)) { AIReactionContactDelivery(t.Database(), t.Resources(), 1); }
S2_TEST(UpstreamAIReactionRetreatSuspect, Game().InGameDirectory().Timeout(60)) { AIReactionContactDelivery(t.Database(), t.Resources(), 2); }
S2_TEST(UpstreamAIReactionFearSuspect, Game().InGameDirectory().Timeout(60)) { AIReactionContactDelivery(t.Database(), t.Resources(), 3); }
S2_TEST(UpstreamAIReactionNormalAlly, Game().InGameDirectory().Timeout(60)) { AIReactionContactDelivery(t.Database(), t.Resources(), 4); }
S2_TEST(UpstreamAIReactionNormalAlarm, Game().InGameDirectory().Timeout(60)) { AIReactionContactDelivery(t.Database(), t.Resources(), 5); }
S2_TEST(UpstreamAIFearRouteCalm, Game().InGameDirectory().Timeout(60)) { AIFearRouteRetention(t.Database(), t.Resources(), 0); }
S2_TEST(UpstreamAIFearRouteSuspect, Game().InGameDirectory().Timeout(60)) { AIFearRouteRetention(t.Database(), t.Resources(), 1); }
S2_TEST(UpstreamAIFearRouteEnemy, Game().InGameDirectory().Timeout(60)) { AIFearRouteRetention(t.Database(), t.Resources(), 2); }
S2_TEST(UpstreamAIFearRouteEmpty, Game().InGameDirectory().Timeout(60)) { AIFearRouteRetention(t.Database(), t.Resources(), 3); }
S2_TEST(UpstreamAIPassControlMemoOwn, Game().InGameDirectory().Timeout(60)) { AIPassControlEndMemo(t.Database(), t.Resources(), 0); }
S2_TEST(UpstreamAIPassControlMemoForeign, Game().InGameDirectory().Timeout(60)) { AIPassControlEndMemo(t.Database(), t.Resources(), 1); }
S2_TEST(UpstreamAIPassControlMemoUnbound, Game().InGameDirectory().Timeout(60)) { AIPassControlEndMemo(t.Database(), t.Resources(), 2); }
S2_TEST(UpstreamAIPassControlMemoRestoring, Game().InGameDirectory().Timeout(60)) { AIPassControlEndMemo(t.Database(), t.Resources(), 3); }
S2_TEST(UpstreamAIPassControlAI, Game().InGameDirectory().Timeout(60)) { AIPassControlSnapshots(t.Database(), t.Resources(), 0); }
S2_TEST(UpstreamPlayerTBSDispatchStart, Game().InGameDirectory().Timeout(60)) { PlayerTBSTurnOwnership(t.Database(),t.Resources(),0); }
S2_TEST(UpstreamPlayerTBSDispatchFinish, Game().InGameDirectory().Timeout(60)) { PlayerTBSTurnOwnership(t.Database(),t.Resources(),1); }
S2_TEST(UpstreamPlayerTBSDispatchRealtime, Game().InGameDirectory().Timeout(60)) { PlayerTBSTurnOwnership(t.Database(),t.Resources(),2); }
S2_TEST(UpstreamPlayerTBSDispatchCancel, Game().InGameDirectory().Timeout(60)) { PlayerTBSTurnOwnership(t.Database(),t.Resources(),3); }
S2_TEST(UpstreamPlayerTBSDispatchNullFront, Game().InGameDirectory().Timeout(60)) { PlayerTBSTurnOwnership(t.Database(),t.Resources(),4); }
S2_TEST(UpstreamPlayerTBSDispatchNullMiddle, Game().InGameDirectory().Timeout(60)) { PlayerTBSTurnOwnership(t.Database(),t.Resources(),5); }
S2_TEST(UpstreamAIPassControlHuman, Game().InGameDirectory().Timeout(60)) { AIPassControlSnapshots(t.Database(), t.Resources(), 1); }
S2_TEST(UpstreamAIPassControlForeign, Game().InGameDirectory().Timeout(60)) { AIPassControlSnapshots(t.Database(), t.Resources(), 2); }
S2_TEST(UpstreamAIPassControlRepeat, Game().InGameDirectory().Timeout(60)) { AIPassControlSnapshots(t.Database(), t.Resources(), 3); }
S2_TEST(UpstreamAIAlarmSupportOwnEmpty, Game().InGameDirectory().Timeout(60)) { AIAlarmNearestTarget(t.Database(),t.Resources(),0,true); }
S2_TEST(UpstreamAIAlarmSupportCached, Game().InGameDirectory().Timeout(60)) { AIAlarmNearestTarget(t.Database(),t.Resources(),1,true); }
S2_TEST(UpstreamAIAlarmSupportNeutral, Game().InGameDirectory().Timeout(60)) { AIAlarmNearestTarget(t.Database(),t.Resources(),2,true); }
S2_TEST(UpstreamAIAlarmSupportHuman, Game().InGameDirectory().Timeout(60)) { AIAlarmNearestTarget(t.Database(),t.Resources(),3,true); }
S2_TEST(UpstreamAIAlarmSupportKO, Game().InGameDirectory().Timeout(60)) { AIAlarmNearestTarget(t.Database(),t.Resources(),4,true); }
S2_TEST(UpstreamAIAlarmSupportHostile, Game().InGameDirectory().Timeout(60)) { AIAlarmNearestTarget(t.Database(),t.Resources(),5,true); }
S2_TEST(UpstreamAIAlarmSupportNoSavedOwner, Game().InGameDirectory().Timeout(60)) { AIAlarmNearestTarget(t.Database(),t.Resources(),7,true); }
S2_TEST(UpstreamAIAlarmSupportNoWorld, Game().InGameDirectory().Timeout(60)) { AIAlarmNearestTarget(t.Database(),t.Resources(),8,true); }
S2_TEST(UpstreamAIAlarmSupportNoCommander, Game().InGameDirectory().Timeout(60)) { AIAlarmNearestTarget(t.Database(),t.Resources(),9,true); }
S2_TEST(UpstreamAIAlarmSupportReowned, Game().InGameDirectory().Timeout(60)) { AIAlarmNearestTarget(t.Database(),t.Resources(),11,true); }
S2_TEST(UpstreamAIAlarmSupportTransition, Game().InGameDirectory().Timeout(60)) { AIAlarmNearestTarget(t.Database(),t.Resources(),12,true); }
S2_TEST(UpstreamAIAlarmSupportRollDecline, Game().InGameDirectory().Timeout(60)) { AIAlarmNearestTarget(t.Database(),t.Resources(),13,true); }
S2_TEST(UpstreamAIAlarmTargetOwnEmpty, Game().InGameDirectory().Timeout(60)) { AIAlarmNearestTarget(t.Database(),t.Resources(),0); }
S2_TEST(UpstreamAIAlarmTargetCached, Game().InGameDirectory().Timeout(60)) { AIAlarmNearestTarget(t.Database(),t.Resources(),1); }
S2_TEST(UpstreamAIAlarmTargetNeutral, Game().InGameDirectory().Timeout(60)) { AIAlarmNearestTarget(t.Database(),t.Resources(),2); }
S2_TEST(UpstreamAIAlarmTargetHuman, Game().InGameDirectory().Timeout(60)) { AIAlarmNearestTarget(t.Database(),t.Resources(),3); }
S2_TEST(UpstreamAIAlarmTargetKO, Game().InGameDirectory().Timeout(60)) { AIAlarmNearestTarget(t.Database(),t.Resources(),4); }
S2_TEST(UpstreamAIAlarmTargetHostile, Game().InGameDirectory().Timeout(60)) { AIAlarmNearestTarget(t.Database(),t.Resources(),5); }
S2_TEST(UpstreamAIAlarmTargetNone, Game().InGameDirectory().Timeout(60)) { AIAlarmNearestTarget(t.Database(),t.Resources(),6); }
S2_TEST(UpstreamAIAlarmTargetNoSavedOwner, Game().InGameDirectory().Timeout(60)) { AIAlarmNearestTarget(t.Database(),t.Resources(),7); }
S2_TEST(UpstreamAIAlarmTargetNoWorld, Game().InGameDirectory().Timeout(60)) { AIAlarmNearestTarget(t.Database(),t.Resources(),8); }
S2_TEST(UpstreamAIAlarmTargetNoCommander, Game().InGameDirectory().Timeout(60)) { AIAlarmNearestTarget(t.Database(),t.Resources(),9); }
S2_TEST(UpstreamAIAlarmTargetTie, Game().InGameDirectory().Timeout(60)) { AIAlarmNearestTarget(t.Database(),t.Resources(),10); }
S2_TEST(UpstreamAIAlarmTargetReowned, Game().InGameDirectory().Timeout(60)) { AIAlarmNearestTarget(t.Database(),t.Resources(),11); }
S2_TEST(UpstreamAIAlarmTargetTransition, Game().InGameDirectory().Timeout(60)) { AIAlarmNearestTarget(t.Database(),t.Resources(),12); }
S2_TEST(UpstreamAIAlarmWorldOwnMissing, Game().InGameDirectory().Timeout(60)) { AIAlarmWorldQuery(t.Database(),t.Resources(),0); }
S2_TEST(UpstreamAIAlarmWorldCached, Game().InGameDirectory().Timeout(60)) { AIAlarmWorldQuery(t.Database(),t.Resources(),1); }
S2_TEST(UpstreamAIAlarmWorldNeutral, Game().InGameDirectory().Timeout(60)) { AIAlarmWorldQuery(t.Database(),t.Resources(),2); }
S2_TEST(UpstreamAIAlarmWorldAllied, Game().InGameDirectory().Timeout(60)) { AIAlarmWorldQuery(t.Database(),t.Resources(),3); }
S2_TEST(UpstreamAIAlarmWorldHostile, Game().InGameDirectory().Timeout(60)) { AIAlarmWorldQuery(t.Database(),t.Resources(),4); }
S2_TEST(UpstreamAIAlarmWorldFar, Game().InGameDirectory().Timeout(60)) { AIAlarmWorldQuery(t.Database(),t.Resources(),5); }
S2_TEST(UpstreamAIAlarmWorldKO, Game().InGameDirectory().Timeout(60)) { AIAlarmWorldQuery(t.Database(),t.Resources(),6); }
S2_TEST(UpstreamAIAlarmWorldHuman, Game().InGameDirectory().Timeout(60)) { AIAlarmWorldQuery(t.Database(),t.Resources(),7); }
S2_TEST(UpstreamAIAlarmWorldTransition, Game().InGameDirectory().Timeout(60)) { AIAlarmWorldQuery(t.Database(),t.Resources(),8); }
S2_TEST(UpstreamAIAlarmWorldNoSavedOwner, Game().InGameDirectory().Timeout(60)) { AIAlarmWorldQuery(t.Database(),t.Resources(),9); }
S2_TEST(UpstreamAIAlarmWorldOtherSavedOwner, Game().InGameDirectory().Timeout(60)) { AIAlarmWorldQuery(t.Database(),t.Resources(),10); }
S2_TEST(UpstreamAIAlarmWorldNoCommander, Game().InGameDirectory().Timeout(60)) { AIAlarmWorldQuery(t.Database(),t.Resources(),11); }
S2_TEST(UpstreamAIAlarmWorldNoWorld, Game().InGameDirectory().Timeout(60)) { AIAlarmWorldQuery(t.Database(),t.Resources(),12); }
S2_TEST(UpstreamAIAlarmWorldReowned, Game().InGameDirectory().Timeout(60)) { AIAlarmWorldQuery(t.Database(),t.Resources(),13); }
S2_TEST(UpstreamAIAlarmDeliveryLive, Game().InGameDirectory().Timeout(60)) { AIAlarmDelivery(t.Database(), t.Resources(), 0); }
S2_TEST(UpstreamAIAlarmDeliveryCallerPlanHP, Game().InGameDirectory().Timeout(60)) { AIAlarmDelivery(t.Database(), t.Resources(), 1); }
S2_TEST(UpstreamAIAlarmDeliveryEnemyPlanHP, Game().InGameDirectory().Timeout(60)) { AIAlarmDelivery(t.Database(), t.Resources(), 2); }
S2_TEST(UpstreamAIAlarmDeliveryRecipientPlanHP, Game().InGameDirectory().Timeout(60)) { AIAlarmDelivery(t.Database(), t.Resources(), 3); }
S2_TEST(UpstreamAIAlarmDeliveryCallerKO, Game().InGameDirectory().Timeout(60)) { AIAlarmDelivery(t.Database(), t.Resources(), 4); }
S2_TEST(UpstreamAIAlarmDeliveryEnemyKO, Game().InGameDirectory().Timeout(60)) { AIAlarmDelivery(t.Database(), t.Resources(), 5); }
S2_TEST(UpstreamAIAlarmDeliveryRecipientKO, Game().InGameDirectory().Timeout(60)) { AIAlarmDelivery(t.Database(), t.Resources(), 6); }
S2_TEST(UpstreamAIAlarmDeliveryHumanRecipient, Game().InGameDirectory().Timeout(60)) { AIAlarmDelivery(t.Database(), t.Resources(), 7); }
S2_TEST(UpstreamAIAlarmDeliveryHumanCaller, Game().InGameDirectory().Timeout(60)) { AIAlarmDelivery(t.Database(), t.Resources(), 8); }
S2_TEST(UpstreamAIAlarmDeliveryLocked, Game().InGameDirectory().Timeout(60)) { AIAlarmDelivery(t.Database(), t.Resources(), 9); }
S2_TEST(UpstreamAIAlarmDeliveryDirty, Game().InGameDirectory().Timeout(60)) { AIAlarmDelivery(t.Database(), t.Resources(), 10); }
S2_TEST(UpstreamAIAlarmDeliveryFar, Game().InGameDirectory().Timeout(60)) { AIAlarmDelivery(t.Database(), t.Resources(), 11); }
S2_TEST(UpstreamAIAlarmDeliveryNoEnemy, Game().InGameDirectory().Timeout(60)) { AIAlarmDelivery(t.Database(), t.Resources(), 12); }
S2_TEST(UpstreamAIAlarmDeliveryNoCaller, Game().InGameDirectory().Timeout(60)) { AIAlarmDelivery(t.Database(), t.Resources(), 13); }
S2_TEST(UpstreamAIFearAPStand, Game().InGameDirectory().Timeout(60)) { AIFearAPReservation(t.Database(), t.Resources(), 0); }
S2_TEST(UpstreamAIFearAPCrouch, Game().InGameDirectory().Timeout(60)) { AIFearAPReservation(t.Database(), t.Resources(), 1); }
S2_TEST(UpstreamAIFearAPProne, Game().InGameDirectory().Timeout(60)) { AIFearAPReservation(t.Database(), t.Resources(), 2); }
S2_TEST(UpstreamAIFearAPEqual, Game().InGameDirectory().Timeout(60)) { AIFearAPReservation(t.Database(), t.Resources(), 3); }
S2_TEST(UpstreamAIFearAPBelow, Game().InGameDirectory().Timeout(60)) { AIFearAPReservation(t.Database(), t.Resources(), 4); }
S2_TEST(UpstreamAIFearAPZero, Game().InGameDirectory().Timeout(60)) { AIFearAPReservation(t.Database(), t.Resources(), 5); }
S2_TEST(UpstreamAIFearAPAPCheat, Game().InGameDirectory().Timeout(60)) { AIFearAPReservation(t.Database(), t.Resources(), 6); }
S2_TEST(UpstreamAIFearAPSequenceCheat, Game().InGameDirectory().Timeout(60)) { AIFearAPReservation(t.Database(), t.Resources(), 7); }
S2_TEST(UpstreamAIFearAPCalm, Game().InGameDirectory().Timeout(60)) { AIFearAPReservation(t.Database(), t.Resources(), 8); }
S2_TEST(UpstreamAIFearAPEnemy, Game().InGameDirectory().Timeout(60)) { AIFearAPReservation(t.Database(), t.Resources(), 9); }
S2_TEST(UpstreamAIFearAPPerk, Game().InGameDirectory().Timeout(60)) { AIFearAPReservation(t.Database(), t.Resources(), 10); }
S2_TEST(UpstreamAIFearAPPerkZero, Game().InGameDirectory().Timeout(60)) { AIFearAPReservation(t.Database(), t.Resources(), 11); }
S2_TEST(UpstreamAIFearAPRun, Game().InGameDirectory().Timeout(60)) { AIFearAPReservation(t.Database(), t.Resources(), 12); }
S2_TEST(UpstreamMissionOverlayReadiness) { MissionOverlayReadiness(); }
S2_TEST(UpstreamAIPlayerMissionReadiness) { AIPlayerMissionReadiness(); }
S2_TEST(UpstreamSoundIconVisibility) { OverlayIconVisibility(false); }
S2_TEST(UpstreamTrapIconVisibility) { OverlayIconVisibility(true); }
S2_TEST(UpstreamEnemyIconVisibility, Game().InGameDirectory().Timeout(60)) { EnemyIconVisibility(t.Database(), t.Resources()); }
S2_TEST(UpstreamFinishedMusicSilence, Database().InGameDirectory().HeadlessAudio().Timeout(60)) { FinishedMusicSilence(t.Database()); }
S2_TEST(UpstreamHolsteredHeavyWeaponMesh, Game().InGameDirectory().Timeout(60)) { HolsteredHeavyWeaponMesh(t.Database(), t.Resources()); }
S2_TEST(UpstreamHiddenActiveItemMesh, Game()) { HolsteredHeavyWeaponMesh(t.Database(),t.Resources(),1); }
S2_TEST(UpstreamExplicitItemActivationVisibility, Game()) { ExplicitItemActivationVisibility(t.Database(),t.Resources()); }
S2_TEST(UpstreamMovementItemActivationVisibility, Game()) { ExplicitItemActivationVisibility(t.Database(),t.Resources(),true); }
S2_TEST(UpstreamHiddenCarriedHeavyMesh, Game()) { HolsteredHeavyWeaponMesh(t.Database(),t.Resources(),2); }
S2_TEST(UpstreamScriptHolsterPersistence, Game().InGameDirectory().Timeout(60)) { ScriptHolsterPersistence(t.Database(), t.Resources()); }
S2_TEST(UpstreamMovementHolsterPolicy, Game().InGameDirectory().Timeout(60)) { MovementHolsterPolicy(t.Database(), t.Resources()); }
S2_TEST(UpstreamShortInactiveMovement, Game().InGameDirectory().Timeout(60))
{
    MovementHolsterPolicy(t.Database(), t.Resources(), MovementHolsterCheck::ShortInactive);
}
S2_TEST(UpstreamHiddenActiveMovement, Game().InGameDirectory().Timeout(60))
{
    MovementHolsterPolicy(t.Database(), t.Resources(), MovementHolsterCheck::HiddenActive);
}
S2_TEST(UpstreamEquipmentHolsterReset, Game().InGameDirectory().Timeout(60)) { ExplicitWeaponActivation(t.Database(), t.Resources(), false); }
S2_TEST(UpstreamMovementHolsterReset, Game().InGameDirectory().Timeout(60)) { ExplicitWeaponActivation(t.Database(), t.Resources(), true); }
S2_TEST(UpstreamMovementFirstStepWait, Game().InGameDirectory().Timeout(60)) { MovementFirstStepWaitTimer(t.Database(), t.Resources()); }
S2_TEST(UpstreamMovementCollisionHiddenOther, Game()) { MovementCollisionReveal(t.Database(),t.Resources(),false,true); }
S2_TEST(UpstreamMovementCollisionHiddenOwn, Game()) { MovementCollisionReveal(t.Database(),t.Resources(),true,true); }
S2_TEST(UpstreamMovementCollisionVisibleOther, Game()) { MovementCollisionReveal(t.Database(),t.Resources(),false,false); }
S2_TEST(UpstreamBulletDecalScene, Game().InGameDirectory().UserProfile().Label("extended").Label("native-display"))
{
    BulletDecalEquipmentTarget(t.Database(),t.Resources(),true,true);
}
S2_TEST(UpstreamBulletImpactPositive, Game().InGameDirectory().Timeout(60)) { BulletImpactEffects(t.Database(),t.Resources(),0); }
S2_TEST(UpstreamBulletImpactStopped, Game().InGameDirectory().Timeout(60)) { BulletImpactEffects(t.Database(),t.Resources(),1); }
S2_TEST(UpstreamBulletImpactRejected, Game().InGameDirectory().Timeout(60)) { BulletImpactEffects(t.Database(),t.Resources(),2); }
S2_TEST(UpstreamBulletImpactVisualExit, Game().InGameDirectory().Timeout(60)) { BulletImpactEffects(t.Database(),t.Resources(),3); }
S2_TEST(UpstreamBulletImpactOtherReceiver, Game().InGameDirectory().Timeout(60)) { BulletImpactEffects(t.Database(),t.Resources(),4); }
S2_TEST(UpstreamBulletImpactBloodOff, Game().InGameDirectory().Timeout(60)) { BulletImpactEffects(t.Database(),t.Resources(),5); }
S2_TEST(UpstreamBulletImpactNonbloodOff, Game().InGameDirectory().Timeout(60)) { BulletImpactEffects(t.Database(),t.Resources(),6); }
S2_TEST(UpstreamBulletImpactSurfaceExit, Game().InGameDirectory().Timeout(60)) { BulletImpactEffects(t.Database(),t.Resources(),7); }
S2_TEST(UpstreamBulletImpactFloor, Game().InGameDirectory().Timeout(60)) { BulletImpactEffects(t.Database(),t.Resources(),8); }
S2_TEST(UpstreamBulletImpactDisabled, Game().InGameDirectory().Timeout(60)) { BulletImpactEffects(t.Database(),t.Resources(),9); }
S2_TEST(UpstreamBulletImpactUnitDisabled, Game().InGameDirectory().Timeout(60)) { BulletImpactEffects(t.Database(),t.Resources(),10); }
S2_TEST(UpstreamBulletImpactNullArmor, Game().InGameDirectory().Timeout(60)) { BulletImpactEffects(t.Database(),t.Resources(),11); }
S2_TEST(UpstreamBulletImpactDodgeOrder, Game().InGameDirectory().Timeout(60)) { BulletImpactEffects(t.Database(),t.Resources(),12); }
S2_TEST(UpstreamBulletDecalHuman, Game()) { BulletDecalEquipmentTarget(t.Database(),t.Resources(),false); }
S2_TEST(UpstreamBulletDecalPanzerklein, Game()) { BulletDecalEquipmentTarget(t.Database(),t.Resources(),true); }
S2_TEST(UpstreamMovementRotationCreateWire, Game()) { MovementRotationQueueWire(t.Database(),t.Resources(),0); }
S2_TEST(UpstreamMovementRotationCancelWire, Game()) { MovementRotationQueueWire(t.Database(),t.Resources(),1); }
S2_TEST(UpstreamMovementRotationRerouteWire, Game()) { MovementRotationQueueWire(t.Database(),t.Resources(),2); }
S2_TEST(UpstreamMovementRotateContinuation, Game()) { MovementRerouteContinuation(t.Database(),t.Resources(),false); }
S2_TEST(UpstreamMovementStrafeContinuation, Game()) { MovementRerouteContinuation(t.Database(),t.Resources(),true); }
S2_TEST(UpstreamMovementWaitingReroute, Game()) { MovementBlockedWalkingTrajectory(t.Database(),t.Resources(),true); }
S2_TEST(UpstreamMovementRerouteFinalStep, Game()) { MovementRerouteFinalStep(t.Database(),t.Resources()); }
S2_TEST(UpstreamMovementEndRotateWire, Game()) { MovementEndRotateWire(t.Database(),t.Resources(),false); }
S2_TEST(UpstreamMovementLegacyEndRotateWire, Game()) { MovementEndRotateWire(t.Database(),t.Resources(),true); }
S2_TEST(UpstreamMovementBlockedWalking, Game()) { MovementBlockedWalkingTrajectory(t.Database(),t.Resources()); }
S2_TEST(UpstreamMovementTerminalFinished, Game().InGameDirectory().Timeout(60)) { MovementTerminalCompletion(t.Database(), t.Resources(), false); }
S2_TEST(UpstreamMovementTerminalFailed, Game().InGameDirectory().Timeout(60)) { MovementTerminalCompletion(t.Database(), t.Resources(), true); }
S2_TEST(UpstreamMovementActionCamera, Game().InGameDirectory().Timeout(60)) { MovementActionCamera(t.Database(), t.Resources()); }
S2_TEST(UpstreamCannonPersonalPoseReload, Game()) { CannonPersonalPose(t.Database(),t.Resources(),0); }
S2_TEST(UpstreamCannonPersonalPoseNoReload, Game()) { CannonPersonalPose(t.Database(),t.Resources(),1); }
S2_TEST(UpstreamCannonPersonalPoseUnconscious, Game()) { CannonPersonalPose(t.Database(),t.Resources(),2); }
S2_TEST(UpstreamCannonPersonalPoseDead, Game()) { CannonPersonalPose(t.Database(),t.Resources(),3); }
S2_TEST(UpstreamCannonPersonalPoseCancel, Game()) { CannonPersonalPose(t.Database(),t.Resources(),4); }
S2_TEST(UpstreamCannonPersonalPoseRestored, Game()) { CannonPersonalPose(t.Database(),t.Resources(),5); }
S2_TEST(UpstreamCannonDismountLive, Game()) { CannonDismountClip(t.Database(),t.Resources(),0); }
S2_TEST(UpstreamCannonDismountUnconscious, Game()) { CannonDismountClip(t.Database(),t.Resources(),1); }
S2_TEST(UpstreamCannonDismountDead, Game()) { CannonDismountClip(t.Database(),t.Resources(),2); }
S2_TEST(UpstreamCannonDismountRestored, Game()) { CannonDismountClip(t.Database(),t.Resources(),3); }
S2_TEST(UpstreamLadderDoorPathEntry, Game()) { LadderDoorPath(t.Database(),t.Resources(),0); }
S2_TEST(UpstreamLadderDoorPathAligned, Game()) { LadderDoorPath(t.Database(),t.Resources(),1); }
S2_TEST(UpstreamLadderDoorPathMove, Game()) { LadderDoorPath(t.Database(),t.Resources(),2); }
S2_TEST(UpstreamLadderDoorPathTurn, Game()) { LadderDoorPath(t.Database(),t.Resources(),3); }
S2_TOOL("animation-reseat-write-legacy", 3) { WriteLegacyAnimationWalk(arguments[0],arguments[1],arguments[2]); }
S2_TEST(UpstreamAnimationReseatLadderRecalc, Game()) { AnimationReseat(t.Database(),t.Resources(),0); }
S2_TEST(UpstreamAnimationReseatLadderStop, Game()) { AnimationReseat(t.Database(),t.Resources(),1); }
S2_TEST(UpstreamAnimationReseatRestoredLadderRecalc, Game()) { AnimationReseat(t.Database(),t.Resources(),2); }
S2_TEST(UpstreamAnimationReseatRestoredLadderStop, Game()) { AnimationReseat(t.Database(),t.Resources(),3); }
S2_TEST(UpstreamAnimationReseatWalkRecalc, Game()) { AnimationReseat(t.Database(),t.Resources(),4); }
S2_TEST(UpstreamAnimationReseatWalkStop, Game()) { AnimationReseat(t.Database(),t.Resources(),5); }
S2_TEST(UpstreamAnimationReseatTurnRecalc, Game()) { AnimationReseat(t.Database(),t.Resources(),6); }
S2_TEST(UpstreamAnimationReseatTurnStop, Game()) { AnimationReseat(t.Database(),t.Resources(),7); }
S2_TEST(UpstreamAnimationReseatEndTurnRecalc, Game()) { AnimationReseat(t.Database(),t.Resources(),8); }
S2_TEST(UpstreamAnimationReseatEndTurnStop, Game()) { AnimationReseat(t.Database(),t.Resources(),9); }
S2_TEST(UpstreamAnimationReseatAimRecalc, Game()) { AnimationReseat(t.Database(),t.Resources(),10); }
S2_TEST(UpstreamAnimationReseatAimStop, Game()) { AnimationReseat(t.Database(),t.Resources(),11); }
S2_TEST(UpstreamAnimationReseatCannonRecalc, Game()) { AnimationReseat(t.Database(),t.Resources(),12); }
S2_TEST(UpstreamAnimationReseatCannonStop, Game()) { AnimationReseat(t.Database(),t.Resources(),13); }
S2_TEST(UpstreamAnimationReseatLegacyWalkRecalc, Game())
{
    AnimationReseat(t.Database(),t.Resources(),14,t.Fixture("animation-walk-before-reseat.bin"));
}
S2_TEST(UpstreamAnimationReseatLegacyWalkStop, Game())
{
    AnimationReseat(t.Database(),t.Resources(),15,t.Fixture("animation-walk-before-reseat.bin"));
}
S2_TEST(UpstreamCannonExitAlive, Game()) { CannonExitIncapacitated(t.Database(),t.Resources(),0); }
S2_TEST(UpstreamCannonExitUnconscious, Game()) { CannonExitIncapacitated(t.Database(),t.Resources(),1); }
S2_TEST(UpstreamCannonExitDead, Game()) { CannonExitIncapacitated(t.Database(),t.Resources(),2); }
S2_TOOL("cannon-entry-legacy-write", 3) { WriteLegacyCannonEntryFixture(arguments[0],arguments[1],arguments[2]); }
S2_TEST(UpstreamCannonEntryLegacy, Game()) { LegacyCannonEntryCompletion(t.Database(),t.Resources(),t.Fixture("cannon-entry-before-deferred.bin")); }
S2_TEST(UpstreamCannonEntryCompletion, Game()) { CannonEntryCompletion(t.Database(),t.Resources()); }
S2_TEST(UpstreamAICannonRouteLook, Game().InGameDirectory().Timeout(60)) { AIMountedRoute(t.Database(),t.Resources(),0); }
S2_TEST(UpstreamAICannonRoutePath, Game().InGameDirectory().Timeout(60)) { AIMountedRoute(t.Database(),t.Resources(),1); }
S2_TEST(UpstreamAICannonRouteWishPose, Game().InGameDirectory().Timeout(60)) { AIMountedRoute(t.Database(),t.Resources(),2); }
S2_TEST(UpstreamAICannonRouteStrafe, Game().InGameDirectory().Timeout(60)) { AIMountedRoute(t.Database(),t.Resources(),3); }
S2_TEST(UpstreamAICannonRouteHide, Game().InGameDirectory().Timeout(60)) { AIMountedRoute(t.Database(),t.Resources(),4); }
S2_TEST(UpstreamAICannonRouteUnmounted, Game().InGameDirectory().Timeout(60)) { AIMountedRoute(t.Database(),t.Resources(),5); }
S2_TEST(UpstreamAICannonRouteShootMode, Game().InGameDirectory().Timeout(60)) { AIMountedRoute(t.Database(),t.Resources(),6); }
S2_TEST(UpstreamAICannonRouteWait, Game().InGameDirectory().Timeout(60)) { AIMountedRoute(t.Database(),t.Resources(),7); }
S2_TEST(UpstreamAICannonRouteRestored, Game().InGameDirectory().Timeout(60)) { AIMountedRoute(t.Database(),t.Resources(),8); }
S2_TEST(UpstreamAICannonUndockPlanLive, Game().InGameDirectory().Timeout(60)) { AICannonUndockPlan(t.Database(),t.Resources(),0); }
S2_TEST(UpstreamAICannonUndockPlanNullLog, Game().InGameDirectory().Timeout(60)) { AICannonUndockPlan(t.Database(),t.Resources(),1); }
S2_TEST(UpstreamAICannonUndockPlanNoCannon, Game().InGameDirectory().Timeout(60)) { AICannonUndockPlan(t.Database(),t.Resources(),2); }
S2_TEST(UpstreamAICannonUndockPlanNullServer, Game().InGameDirectory().Timeout(60)) { AICannonUndockPlan(t.Database(),t.Resources(),3); }
S2_TEST(UpstreamAICannonUndockPlanInvalidServer, Game().InGameDirectory().Timeout(60)) { AICannonUndockPlan(t.Database(),t.Resources(),4); }
S2_TEST(UpstreamCannonEntryAnimation, Game()) { CannonEntryAnimation(t.Database(),t.Resources()); }
S2_TEST(UpstreamMountedReloadWeapon, Game().InGameDirectory().Timeout(60)) { MountedReloadWeapon(t.Database(), t.Resources()); }
S2_TEST(UpstreamQueuedAimSnapMove, Game()) { QueuedAim(t.Database(),t.Resources(),0); }
S2_TEST(UpstreamQueuedAimSnapTurn, Game()) { QueuedAim(t.Database(),t.Resources(),1); }
S2_TEST(UpstreamQueuedAimSnapPose, Game()) { QueuedAim(t.Database(),t.Resources(),2); }
S2_TEST(UpstreamQueuedAimShortMove, Game()) { QueuedAim(t.Database(),t.Resources(),3); }
S2_TEST(UpstreamQueuedAimShortTurn, Game()) { QueuedAim(t.Database(),t.Resources(),4); }
S2_TEST(UpstreamQueuedAimShortPose, Game()) { QueuedAim(t.Database(),t.Resources(),5); }
S2_TEST(UpstreamQueuedAimColdMove, Game()) { QueuedAim(t.Database(),t.Resources(),6); }
S2_TEST(UpstreamQueuedAimColdTurn, Game()) { QueuedAim(t.Database(),t.Resources(),7); }
S2_TEST(UpstreamQueuedAimColdPose, Game()) { QueuedAim(t.Database(),t.Resources(),8); }
S2_TEST(UpstreamQueuedAimDirectAimed, Game()) { QueuedAim(t.Database(),t.Resources(),9); }
S2_TEST(UpstreamQueuedAimEmptyAimed, Game()) { QueuedAim(t.Database(),t.Resources(),10); }
S2_TEST(UpstreamQueuedAimNestedMove, Game()) { QueuedAim(t.Database(),t.Resources(),11); }
S2_TEST(UpstreamQueuedAimNestedTurn, Game()) { QueuedAim(t.Database(),t.Resources(),12); }
S2_TEST(UpstreamQueuedAimBounceMove, Game()) { QueuedAim(t.Database(),t.Resources(),13); }
S2_TEST(UpstreamQueuedAimBounceTurn, Game()) { QueuedAim(t.Database(),t.Resources(),14); }
S2_TEST(UpstreamQueuedAimBouncePose, Game()) { QueuedAim(t.Database(),t.Resources(),15); }
S2_TEST(UpstreamQueuedAimSamePosition, Game()) { QueuedAim(t.Database(),t.Resources(),16); }
S2_TEST(UpstreamQueuedAimDirectCold, Game()) { QueuedAim(t.Database(),t.Resources(),17); }
S2_TEST(UpstreamQueuedAimEmptyCold, Game()) { QueuedAim(t.Database(),t.Resources(),18); }
S2_TEST(UpstreamQueuedAimColdNestedMove, Game()) { QueuedAim(t.Database(),t.Resources(),19); }
S2_TEST(UpstreamBurstPreviewCold, Game()) { BurstPreview(t.Database(),t.Resources(),0); }
S2_TEST(UpstreamBurstPreviewAimed, Game()) { BurstPreview(t.Database(),t.Resources(),1); }
S2_TEST(UpstreamBurstPreviewExactBudget, Game()) { BurstPreview(t.Database(),t.Resources(),2); }
S2_TEST(UpstreamBurstPreviewLowBudget, Game()) { BurstPreview(t.Database(),t.Resources(),3); }
S2_TEST(UpstreamBurstPreviewNested, Game()) { BurstPreview(t.Database(),t.Resources(),4); }
S2_TEST(UpstreamBurstPreviewReload, Game()) { BurstPreview(t.Database(),t.Resources(),5); }
S2_TEST(UpstreamBurstPreviewPerkCold, Game()) { BurstPreview(t.Database(),t.Resources(),6); }
S2_TEST(UpstreamBurstPreviewPerkAimed, Game()) { BurstPreview(t.Database(),t.Resources(),7); }
S2_TEST(UpstreamBurstPreviewSnapControl, Game()) { BurstPreview(t.Database(),t.Resources(),8); }
S2_TEST(UpstreamBurstPreviewAimedControl, Game()) { BurstPreview(t.Database(),t.Resources(),9); }
S2_TEST(UpstreamBurstPreviewLongControl, Game()) { BurstPreview(t.Database(),t.Resources(),10); }
S2_TEST(UpstreamBurstPreviewPayCold, Game()) { BurstPreview(t.Database(),t.Resources(),11); }
S2_TEST(UpstreamBurstPreviewPayAimed, Game()) { BurstPreview(t.Database(),t.Resources(),12); }
S2_TEST(UpstreamBurstPreviewPayPerk, Game()) { BurstPreview(t.Database(),t.Resources(),13); }
S2_TEST(UpstreamBurstPreviewDryBudget, Game()) { BurstPreview(t.Database(),t.Resources(),14); }
S2_TEST(UpstreamBurstPreviewSingleRound, Game()) { BurstPreview(t.Database(),t.Resources(),15); }
S2_TEST(UpstreamBurstPreviewZeroLength, Game()) { BurstPreview(t.Database(),t.Resources(),16); }
S2_TEST(UpstreamBurstPreviewOneLength, Game()) { BurstPreview(t.Database(),t.Resources(),17); }
S2_TEST(UpstreamWeaponPreparationUnarmed, Game()) { WeaponPreparation(t.Database(),t.Resources(),0); }
S2_TEST(UpstreamWeaponPreparationHeld, Game()) { WeaponPreparation(t.Database(),t.Resources(),1); }
S2_TEST(UpstreamWeaponPreparationHeldPerk, Game()) { WeaponPreparation(t.Database(),t.Resources(),2); }
S2_TEST(UpstreamWeaponPreparationMounted, Game()) { WeaponPreparation(t.Database(),t.Resources(),3); }
S2_TEST(UpstreamWeaponPreparationMountedPerk, Game()) { WeaponPreparation(t.Database(),t.Resources(),4); }
S2_TEST(UpstreamWeaponPreparationUnarmedPerk, Game()) { WeaponPreparation(t.Database(),t.Resources(),5); }
S2_TEST(UpstreamWeaponPreparationBounds, Game()) { WeaponPreparation(t.Database(),t.Resources(),6); }
S2_TEST(UpstreamWeaponPreparationBoundsPerk, Game()) { WeaponPreparation(t.Database(),t.Resources(),7); }
S2_TEST(UpstreamWeaponPreparationMelee, Game()) { WeaponPreparation(t.Database(),t.Resources(),8); }
S2_TEST(UpstreamWeaponPreparationMeleePerk, Game()) { WeaponPreparation(t.Database(),t.Resources(),9); }
S2_TEST(UpstreamWeaponPreparationSpend, Game()) { WeaponPreparation(t.Database(),t.Resources(),10); }
S2_TEST(UpstreamWeaponPreparationSpendPerk, Game()) { WeaponPreparation(t.Database(),t.Resources(),11); }
S2_TEST(UpstreamReservedAPCarefulReload, Game()) { ReservedAP(t.Database(),t.Resources(),0); }
S2_TEST(UpstreamReservedAPCarefulNested, Game()) { ReservedAP(t.Database(),t.Resources(),1); }
S2_TEST(UpstreamReservedAPLongBurstReload, Game()) { ReservedAP(t.Database(),t.Resources(),2); }
S2_TEST(UpstreamReservedAPLongBurstNested, Game()) { ReservedAP(t.Database(),t.Resources(),3); }
S2_TEST(UpstreamReservedAPCarefulFloor, Game()) { ReservedAP(t.Database(),t.Resources(),4); }
S2_TEST(UpstreamReservedAPLongBurstFloor, Game()) { ReservedAP(t.Database(),t.Resources(),5); }
S2_TEST(UpstreamReservedAPSnapReload, Game()) { ReservedAP(t.Database(),t.Resources(),6); }
S2_TEST(UpstreamReservedAPAimedReload, Game()) { ReservedAP(t.Database(),t.Resources(),7); }
S2_TEST(UpstreamReservedAPShortBurstReload, Game()) { ReservedAP(t.Database(),t.Resources(),8); }
S2_TEST(UpstreamReservedAPCarefulDirect, Game()) { ReservedAP(t.Database(),t.Resources(),9); }
S2_TEST(UpstreamReservedAPLongBurstDirect, Game()) { ReservedAP(t.Database(),t.Resources(),10); }
S2_TEST(UpstreamReservedAPReloadOnly, Game()) { ReservedAP(t.Database(),t.Resources(),11); }
S2_TEST(UpstreamReservedAPCarefulHolstered, Game()) { ReservedAP(t.Database(),t.Resources(),12); }
S2_TEST(UpstreamReservedAPLongBurstHolstered, Game()) { ReservedAP(t.Database(),t.Resources(),13); }
S2_TEST(UpstreamReservedAPCarefulDirectFloor, Game()) { ReservedAP(t.Database(),t.Resources(),14); }
S2_TEST(UpstreamReservedAPLongBurstDirectFloor, Game()) { ReservedAP(t.Database(),t.Resources(),15); }
S2_TEST(UpstreamReservedAPCarefulMove, Game()) { ReservedAP(t.Database(),t.Resources(),16); }
S2_TEST(UpstreamReservedAPSnapMove, Game()) { ReservedAP(t.Database(),t.Resources(),17); }
S2_TEST(UpstreamApproachRetryPickup, Game()) { ApproachRetry(t.Database(),t.Resources(),0); }
S2_TEST(UpstreamApproachRetryPKTalk, Game()) { ApproachRetry(t.Database(),t.Resources(),1); }
S2_TEST(UpstreamApproachRetryPKTransfer, Game()) { ApproachRetry(t.Database(),t.Resources(),2); }
S2_TEST(UpstreamApproachRetryImmobilePickup, Game()) { ApproachRetry(t.Database(),t.Resources(),3); }
S2_TEST(UpstreamApproachRetryImmobilePKTalk, Game()) { ApproachRetry(t.Database(),t.Resources(),4); }
S2_TEST(UpstreamApproachRetryImmobilePKTransfer, Game()) { ApproachRetry(t.Database(),t.Resources(),5); }
S2_TEST(UpstreamApproachRetryNoWidePickup, Game()) { ApproachRetry(t.Database(),t.Resources(),6); }
S2_TEST(UpstreamApproachRetryReadyPickup, Game()) { ApproachRetry(t.Database(),t.Resources(),7); }
S2_TEST(UpstreamPickupRadiiHintImmobile, Game()) { PickupRadii(t.Database(),t.Resources(),0); }
S2_TEST(UpstreamPickupRadiiHintMobile, Game()) { PickupRadii(t.Database(),t.Resources(),1); }
S2_TEST(UpstreamPickupRadiiDummyMarker, Game()) { PickupRadii(t.Database(),t.Resources(),2); }
S2_TEST(UpstreamPickupRadiiOrdinaryApproach, Game()) { PickupRadii(t.Database(),t.Resources(),3); }
S2_TEST(UpstreamPickupRadiiNearOrdinary, Game()) { PickupRadii(t.Database(),t.Resources(),4); }
S2_TEST(UpstreamPickupRadiiHintOutside, Game()) { PickupRadii(t.Database(),t.Resources(),5); }
S2_TEST(UpstreamPickupRadiiCrouchedHint, Game()) { PickupRadii(t.Database(),t.Resources(),6); }
S2_TEST(UpstreamPickupRadiiProneHint, Game()) { PickupRadii(t.Database(),t.Resources(),7); }
S2_TEST(UpstreamPickupRadiiHintTransferMargin, Game()) { PickupRadii(t.Database(),t.Resources(),8); }
S2_TEST(UpstreamPickupRadiiDummyTransfer, Game()) { PickupRadii(t.Database(),t.Resources(),9); }
S2_TEST(UpstreamPickupRadiiHintTransferOutside, Game()) { PickupRadii(t.Database(),t.Resources(),10); }
S2_TEST(UpstreamPickupRadiiOrdinaryTransfer, Game()) { PickupRadii(t.Database(),t.Resources(),11); }
S2_TEST(UpstreamStandingTalkStanding, Game()) { StandingTalk(t.Database(),t.Resources(),0); }
S2_TEST(UpstreamStandingTalkCrouched, Game()) { StandingTalk(t.Database(),t.Resources(),1); }
S2_TEST(UpstreamStandingTalkProne, Game()) { StandingTalk(t.Database(),t.Resources(),2); }
S2_TEST(UpstreamStandingTalkImmobileCrouched, Game()) { StandingTalk(t.Database(),t.Resources(),3); }
S2_TEST(UpstreamStandingTalkImmobileProne, Game()) { StandingTalk(t.Database(),t.Resources(),4); }
S2_TEST(UpstreamStandingTalkImmobileStanding, Game()) { StandingTalk(t.Database(),t.Resources(),5); }
S2_TEST(UpstreamStandingTalkDisabledTarget, Game()) { StandingTalk(t.Database(),t.Resources(),6); }
S2_TEST(UpstreamStandingTalkNonHero, Game()) { StandingTalk(t.Database(),t.Resources(),7); }
S2_TEST(UpstreamStandingTalkTurning, Game()) { StandingTalk(t.Database(),t.Resources(),8); }
S2_TEST(UpstreamStandingTalkCrouchedTarget, Game()) { StandingTalk(t.Database(),t.Resources(),9); }
S2_TEST(UpstreamNearbyPickupImmobileLevel, Game()) { NearbyPickup(t.Database(),t.Resources(),0); }
S2_TEST(UpstreamNearbyPickupImmobileAbove, Game()) { NearbyPickup(t.Database(),t.Resources(),1); }
S2_TEST(UpstreamNearbyPickupImmobileBelow, Game()) { NearbyPickup(t.Database(),t.Resources(),2); }
S2_TEST(UpstreamNearbyPickupPlaneBoundary, Game()) { NearbyPickup(t.Database(),t.Resources(),3); }
S2_TEST(UpstreamNearbyPickupPlaneOutside, Game()) { NearbyPickup(t.Database(),t.Resources(),4); }
S2_TEST(UpstreamNearbyPickupBelowBoundary, Game()) { NearbyPickup(t.Database(),t.Resources(),5); }
S2_TEST(UpstreamNearbyPickupAboveBoundary, Game()) { NearbyPickup(t.Database(),t.Resources(),6); }
S2_TEST(UpstreamNearbyPickupMobileTurn, Game()) { NearbyPickup(t.Database(),t.Resources(),7); }
S2_TEST(UpstreamNearbyPickupAlignedControl, Game()) { NearbyPickup(t.Database(),t.Resources(),8); }
S2_TEST(UpstreamNearbyPickupCrouched, Game()) { NearbyPickup(t.Database(),t.Resources(),9); }
S2_TEST(UpstreamNearbyPickupProne, Game()) { NearbyPickup(t.Database(),t.Resources(),10); }
S2_TEST(UpstreamNearbyPickupBelowInside, Game()) { NearbyPickup(t.Database(),t.Resources(),11); }
S2_TEST(UpstreamNearbyPickupAboveInside, Game()) { NearbyPickup(t.Database(),t.Resources(),12); }
S2_TEST(UpstreamReadyActionMobileReload, Game()) { ReadyAction(t.Database(),t.Resources(),0); }
S2_TEST(UpstreamReadyActionImmobileReload, Game()) { ReadyAction(t.Database(),t.Resources(),1); }
S2_TEST(UpstreamReadyActionHolsteredReload, Game()) { ReadyAction(t.Database(),t.Resources(),2); }
S2_TEST(UpstreamReadyActionImmobileHolstered, Game()) { ReadyAction(t.Database(),t.Resources(),3); }
S2_TEST(UpstreamReadyActionUndrawReload, Game()) { ReadyAction(t.Database(),t.Resources(),4); }
S2_TEST(UpstreamReadyActionImmobileUndraw, Game()) { ReadyAction(t.Database(),t.Resources(),5); }
S2_TEST(UpstreamReadyActionInvalidReload, Game()) { ReadyAction(t.Database(),t.Resources(),6); }
S2_TEST(UpstreamReadyActionCrouchedReload, Game()) { ReadyAction(t.Database(),t.Resources(),7); }
S2_TEST(UpstreamReadyActionAlignedShot, Game()) { ReadyAction(t.Database(),t.Resources(),8); }
S2_TEST(UpstreamReadyActionTurningShot, Game()) { ReadyAction(t.Database(),t.Resources(),9); }
S2_TEST(UpstreamReadyActionImmobileShot, Game()) { ReadyAction(t.Database(),t.Resources(),10); }
S2_TEST(UpstreamHolsteredReloadPreparation, Game().InGameDirectory().Timeout(60)) { HolsteredReloadPreparation(t.Database(), t.Resources()); }
S2_TEST(UpstreamEmptyClipAttackEntry, Game()) { EmptyClipAttackEntry(t.Database(),t.Resources()); }
S2_TEST(UpstreamInvalidActionCacheQuery, Game()) { EmptyClipAttackEntry(t.Database(),t.Resources(),true); }
S2_TEST(UpstreamObjectTrapPlacementCursor, Database()) { PlacementCursor(t.Database()); }
S2_TEST(UpstreamMinePlacementCursor, Database()) { PlacementCursor(t.Database(),true); }
S2_TEST(UpstreamReloadActionWire, Game().InGameDirectory().Timeout(60)) { ReloadActionWire(t.Database(), t.Resources()); }
S2_TEST(UpstreamPainVoiceOwner, Game().InGameDirectory().Timeout(60)) { PainVoiceOwner(t.Database(), t.Resources()); }
S2_TEST(UpstreamUnconsciousPainVoice, Game().InGameDirectory().Timeout(60)) { PainVoiceOwner(t.Database(), t.Resources(), true); }
S2_TEST(UpstreamWorldUIRefreshLatch, Game().InGameDirectory().Timeout(60)) { WorldUIRefreshLatch(t.Database(), t.Resources()); }
S2_TEST_CASES(UpstreamFollowCameraCommandPolicy, 0, 4) { FollowCameraCommandPolicy(t.Case()); }
S2_TEST(UpstreamDialogueCameraFilter) { CinematicCameraCommands(0); }
S2_TEST(UpstreamMovieCameraFilter) { CinematicCameraCommands(1); }
S2_TEST(UpstreamFadeCameraFilter) { CinematicCameraCommands(2); }
S2_TEST(UpstreamCompletedZoneRecommendation) { CompletedZoneRecommendation(); }
S2_TEST(UpstreamPerkTooltipParameters) { PerkTooltipParameters(); }
S2_TEST_CASES(UpstreamAmbientVariantEmpty, 0, 5) { AmbientVariantEmpty(t.Case()); }
S2_TEST(UpstreamMechanicalStepSound) { MechanicalStepSound(); }
S2_TEST(UpstreamLuaEmptyDefault) { EmptyLuaDefault(); }
S2_TEST(UpstreamMissingLuaGlobalWarning) { MissingLuaGlobalWarning(); }
S2_TEST(UpstreamSmartAimerBoundary) { SmartAimerBoundary(); }
S2_TEST(UpstreamRestoredPortraitSelection) { RestoredPortraitPanel(false); }
S2_TEST(UpstreamRestoredEmptyPortraits) { RestoredPortraitPanel(true); }
S2_TEST(UpstreamEditEscapeCancel, Spec().DummyVideo()) { EditKeyboardRouting(true); }
S2_TEST(UpstreamEditKeyboardEdges, Spec().DummyVideo()) { EditKeyboardRouting(false); }
S2_TEST(UpstreamNativeCursorPosition, Spec().DummyVideo()) { NativeCursorPositioning(); }
S2_TEST(UpstreamDisabledCursorInput) { DisabledCursorInput(); }
S2_TEST(UpstreamExitMenuSaveVisibility, Game().InGameDirectory().Timeout(60)) { ExitMenuSavePermission(t.Database(),t.Resources(),false); }
S2_TEST(UpstreamExitMenuSaveShortcut, Game().InGameDirectory().Timeout(60)) { ExitMenuSavePermission(t.Database(),t.Resources(),true); }
S2_TEST(UpstreamMainMenuLoadSaveTab, Game().InGameDirectory().UserProfile().Timeout(60)) { MainMenuLoadSaveTab(t.Database(),t.Resources()); }
S2_TOOL("chapter-legacy-fixture-write", 3) { WriteLegacyChapterFixture(arguments[0],arguments[1],arguments[2]); }
S2_TEST(UpstreamScriptSoundStart2D, Game().HeadlessAudio().Label("native-audio")) { ScriptSoundStop(t.Database(),t.Resources(),false,false,500); }
S2_TEST(UpstreamScriptSoundStart3D, Game().HeadlessAudio().Label("native-audio")) { ScriptSoundStop(t.Database(),t.Resources(),true,false,500); }
S2_TEST(UpstreamScriptSoundUnassigned2D, Game().HeadlessAudio().Label("native-audio")) { ScriptSoundStop(t.Database(),t.Resources(),false,true); }
S2_TEST(UpstreamScriptSoundUnassigned3D, Game().HeadlessAudio().Label("native-audio")) { ScriptSoundStop(t.Database(),t.Resources(),true,true); }
S2_TEST(UpstreamScriptSoundStop2D, Game().HeadlessAudio().Label("native-audio")) { ScriptSoundStop(t.Database(),t.Resources(),false); }
S2_TEST(UpstreamScriptSoundStop3D, Game().HeadlessAudio().Label("native-audio")) { ScriptSoundStop(t.Database(),t.Resources(),true); }
S2_TEST(NativeBackdropScriptSound2d, Game().HeadlessAudio().Label("extended").Label("native-display").Label("native-audio"))
{
    BackdropScriptAudio(t.Database(),t.Resources(),false);
}
S2_TEST(NativeMainMenuMapScript, Game().InGameDirectory().UserProfile().Label("extended").Label("native-display"))
{
    MainMenuMapScript(t.Database(),t.Resources());
}
S2_TEST(NativeMainMenuAuthoredScript, Game().InGameDirectory().UserProfile().HeadlessAudio().Label("extended").Label("native-display").Label("native-audio"))
{
    MainMenuMapScript(t.Database(),t.Resources(),true);
}
S2_TEST(NativeMainMenuScriptCadence, Game().InGameDirectory().UserProfile().Label("extended").Label("native-display"))
{
    MainMenuMapScript(t.Database(),t.Resources(),false,true);
}
S2_TEST(NativeMissionLoadingInput, Game().InGameDirectory().UserProfile().Label("extended").Label("native-display").Label("native-input"))
{
    MissionLoadingInput(t.Database(),t.Resources());
}
S2_TEST(NativeMissionSavePolicy, Game().InGameDirectory().UserProfile().Label("extended").Label("native-display"))
{
    MissionSavePolicy(t.Database(),t.Resources());
}
S2_TEST(NativeMissionNetworkSavePolicy, Game().InGameDirectory().UserProfile().Label("extended").Label("native-display"))
{
    MissionSavePolicy(t.Database(),t.Resources(),true);
}
S2_TEST(NativeAIUnitFlash, Game().InGameDirectory().UserProfile().Label("extended").Label("native-display"))
{
    AIUnitFlash(t.Database(),t.Resources());
}
S2_TEST(NativeBodyHoverLabels, Game().InGameDirectory().UserProfile().Label("extended").Label("native-display"))
{
    BodyHoverLabels(t.Database(),t.Resources());
}
S2_TEST(NativeForcedStateCursorCaption, Game().InGameDirectory().UserProfile().Label("extended").Label("native-display"))
{
    ForcedAttackTooltip(t.Database(),t.Resources(),true);
}
S2_TEST(NativeForcedAttackTooltip, Game().InGameDirectory().UserProfile().Label("extended").Label("native-display"))
{
    ForcedAttackTooltip(t.Database(),t.Resources());
}
S2_TEST(NativeHotseatKeyboard, Game().InGameDirectory().UserProfile().Label("extended").Label("native-display"))
{
    HotseatDialogTemplate(t.Database(),t.Resources(),false,true,true);
}
S2_TEST(NativeHotseatKeyboardLegacy, Game().InGameDirectory().UserProfile().Label("extended").Label("native-display"))
{
    HotseatDialogTemplate(t.Database(),t.Resources(),true,true,true);
}
S2_TEST(NativeHotseatHandoff, Game().InGameDirectory().UserProfile().Label("extended").Label("native-display"))
{
    HotseatDialogTemplate(t.Database(),t.Resources(),false,true);
}
S2_TEST(NativeHotseatHandoffLegacy, Game().InGameDirectory().UserProfile().Label("extended").Label("native-display"))
{
    HotseatDialogTemplate(t.Database(),t.Resources(),true,true);
}
S2_TEST(NativeHotseatDialogLegacy, Game().InGameDirectory().UserProfile().Label("extended").Label("native-display"))
{
    HotseatDialogTemplate(t.Database(),t.Resources(),true);
}
S2_TEST(NativeHotseatDialogTemplate, Game().InGameDirectory().UserProfile().Label("extended").Label("native-display"))
{
    HotseatDialogTemplate(t.Database(),t.Resources());
}
S2_TEST(NativeMissionRestartMenu, Game().InGameDirectory().UserProfile().Label("extended").Label("native-display"))
{
    MissionRestartMenu(t.Database(),t.Resources());
}
S2_TEST(NativeMissionNetworkRestartMenu, Game().InGameDirectory().UserProfile().Label("extended").Label("native-display"))
{
    MissionRestartMenu(t.Database(),t.Resources(),true);
}
S2_TEST(NativeMissionSaveMenu, Game().InGameDirectory().UserProfile().Label("extended").Label("native-display"))
{
    MissionSaveMenu(t.Database(),t.Resources());
}
S2_TEST(NativeMissionQuickSave, Game().InGameDirectory().UserProfile().Label("extended").Label("native-display").Label("native-save"))
{
    MissionSaveMenu(t.Database(),t.Resources(),true);
}
S2_TEST_CASES(NativeStoredAuraEvasion, 0, 12, Game().InGameDirectory().Label("extended").Timeout(120))
{
    StoredAuraEvasion(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeMeleeAttackerIgnore, 0, 2, Game().InGameDirectory().Label("extended").Timeout(120))
{
    NativeMeleeAttackerIgnore(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeObjectMeleeRoute, 0, 6, Game().InGameDirectory().Label("extended").Timeout(120))
{
    NativeObjectMeleeRoute(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeObjectMeleeSave, 0, 7, Game().InGameDirectory().Label("extended").Timeout(120))
{
    const int selected=t.Case(); if(selected<6)NativeObjectMeleeSave(t.Database(),t.Resources(),selected); else {Require(selected==6 || selected==7,"unknown object melee filter mode");NativeMeleeTargetFilter(t.Database(),t.Resources(),selected==6?0:3,true);} return;
}
S2_TEST(NativeMeleeGodmodeDedup, Game().InGameDirectory().Label("extended").Timeout(120)) { NativeMeleeTargetFilter(t.Database(),t.Resources(),6); }
S2_TEST(NativeMeleeTargetFilter0, Game().InGameDirectory().Label("extended").Timeout(120)) { NativeMeleeTargetFilter(t.Database(),t.Resources(),0); }
S2_TEST(NativeMeleeTargetFilter1, Game().InGameDirectory().Label("extended").Timeout(120)) { NativeMeleeTargetFilter(t.Database(),t.Resources(),1); }
S2_TEST(NativeMeleeTargetFilter2, Game().InGameDirectory().Label("extended").Timeout(120)) { NativeMeleeTargetFilter(t.Database(),t.Resources(),2); }
S2_TEST(NativeMeleeTargetFilter3, Game().InGameDirectory().Label("extended").Timeout(120)) { NativeMeleeTargetFilter(t.Database(),t.Resources(),3); }
S2_TEST(NativeMeleeTargetFilter4, Game().InGameDirectory().Label("extended").Timeout(120)) { NativeMeleeTargetFilter(t.Database(),t.Resources(),4); }
S2_TEST(NativeMeleeTargetFilter5, Game().InGameDirectory().Label("extended").Timeout(120)) { NativeMeleeTargetFilter(t.Database(),t.Resources(),5); }
S2_TEST_CASES(NativeMeleeWorldContext, 0, 3, Game().InGameDirectory().Label("extended").Timeout(120))
{
    NativeMeleeWorldContext(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativePlainRayRoute, 0, 5, Game().InGameDirectory().Label("extended").Timeout(120))
{
    NativePlainRayRoute(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeMeleeMissGate, 0, 3, Game().InGameDirectory().Label("extended").Timeout(120))
{
    NativeMeleeMissGate(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeFragmentSpeed, 0, 4, Game().InGameDirectory().Label("extended").Timeout(120))
{
    NativeFragmentSpeed(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeScenarioAttackKnockout, 0, 9, Game().InGameDirectory().Label("extended").Timeout(120))
{
    ScenarioAttackKnockout(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeScenarioCarrierDestroyed, 0, 8, Game().InGameDirectory().Label("extended").Timeout(120))
{
    ScenarioCarrierDestroyed(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeTerrainGrassFloor, 0, 1, Game().InGameDirectory().Label("extended").Timeout(120))
{
    TerrainGrassFloor(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeWorldVictimAura, 0, 11, Game().InGameDirectory().Label("extended").Timeout(120))
{
    WorldVictimAuraScope(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeAuraPlayerOwnership, 0, 9, Game().InGameDirectory().Label("extended").Timeout(120))
{
    AuraPlayerOwnership(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeExplosionEvasion, 0, 16, Game().InGameDirectory().Label("extended").Timeout(120))
{
    ExplosionEvasionPerk(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeUnsignedICChance, 0, 7, Game().InGameDirectory().Label("extended").Timeout(120))
{
    UnsignedICChance(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeIncidentalDamage, 0, 7, Game().InGameDirectory().Label("extended").Timeout(120))
{
    IncidentalDamageBase(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeFasterTargeting, 0, 13, Game().InGameDirectory().Label("extended").Timeout(120))
{
    FasterTargetingPerk(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeTargetingBase, 0, 13, Game().InGameDirectory().Label("extended").Timeout(120))
{
    TargetingBaseFormula(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeAdditiveOrder, 0, 11, Game().InGameDirectory().Label("extended").Timeout(120))
{
    AdditiveOrderRegression(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeLiveFamiliarity, 0, 9, Game().InGameDirectory().Label("extended").Timeout(120))
{
    LiveWeaponFamiliarity(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeExplosiveModifierMath, 0, 17, Spec().Label("extended").Timeout(120)) { ExplosiveModifierMath(t.Case()); }
S2_TEST_CASES(NativeCheapGrenadeAP, 0, 13, Game().InGameDirectory().Label("extended").Timeout(120))
{
    CheapGrenadeAPPerk(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeGrenadeTableAP, 0, 8, Game().InGameDirectory().Label("extended").Timeout(120))
{
    GrenadeTableAP(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeCheapKnifeThrowAP, 0, 11, Game().InGameDirectory().Label("extended").Timeout(120))
{
    CheapKnifeThrowAPPerk(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeThrowKnifeBaseAP, 0, 9, Game().InGameDirectory().Label("extended").Timeout(120))
{
    ThrowKnifeBaseAP(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeBetterEvasion, 0, 11, Game().InGameDirectory().Label("extended").Timeout(120))
{
    BetterEvasionPerk(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeCheapMeleeAP, 0, 11, Game().InGameDirectory().Label("extended").Timeout(120))
{
    CheapMeleeAPPerk(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeCorpseTrackerAP, 0, 23, Game().InGameDirectory().Label("extended").Timeout(120))
{
    CorpseTrackerAPPerk(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeCrouchCostsWalk, 0, 15, Game().InGameDirectory().Label("extended").Timeout(120))
{
    CrouchCostsWalkPerk(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeProneCostsCrouch, 0, 15, Game().InGameDirectory().Label("extended").Timeout(120))
{
    ProneCostsCrouchPerk(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativePKUnsupportedPose, 0, 15, Game().InGameDirectory().Label("extended").Timeout(120))
{
    PKUnsupportedPoseCost(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeObserverStealth, 0, 13, Game().InGameDirectory().Label("extended").Timeout(120))
{
    ObserverStealthPerk(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeBetterSpotting, 0, 13, Game().InGameDirectory().Label("extended").Timeout(120))
{
    BetterSpottingPerk(t.Database(),t.Resources(),t.Case());
}
S2_TEST(NativeXPThresholdPC240, Database().InGameDirectory().Label("extended").Timeout(120)) { NativeXPThresholdPC24(t.Database(),0); }
S2_TEST(NativeXPThresholdPC241, Database().InGameDirectory().Label("extended").Timeout(120)) { NativeXPThresholdPC24(t.Database(),1); }
S2_TEST(NativeXPThresholdPC242, Database().InGameDirectory().Label("extended").Timeout(120)) { NativeXPThresholdPC24(t.Database(),2); }
S2_TEST(NativeXPThresholdPC243, Database().InGameDirectory().Label("extended").Timeout(120)) { NativeXPThresholdPC24(t.Database(),3); }
S2_TEST(NativeXPThresholdPC244, Database().InGameDirectory().Label("extended").Timeout(120)) { NativeXPThresholdPC24(t.Database(),4); }
S2_TEST(NativeXPThresholdPC245, Database().InGameDirectory().Label("extended").Timeout(120)) { NativeXPThresholdPC24(t.Database(),5); }
S2_TEST_CASES(NativeKillRewardQuote, 0, 13, Database().InGameDirectory().Label("extended").Timeout(120))
{
    NativeKillRewardQuote(t.Database(),t.Case());
}
S2_TEST_CASES(NativeD1Precision, 0, 3, Database().InGameDirectory().Label("extended").Timeout(120)) { NativeD1Precision(t.Database(),t.Case()); }
S2_TEST_CASES(NativeGrenadeRangeStance, 0, 15, Game().InGameDirectory().Label("extended").Timeout(120))
{
    NativeGrenadeRangeStance(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeGrenadeHideLaunch, 0, 2, Game().InGameDirectory().Label("extended").Timeout(120))
{
    NativeGrenadeHideLaunch(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeGrenadePKLaunch, 0, 2, Game().InGameDirectory().Label("extended").Timeout(120))
{
    NativeGrenadePKLaunch(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeParticleAtlasMargin, 0, 5, Game().InGameDirectory().UserProfile().HeadlessAudio().Label("extended").Timeout(120))
{
    NativeParticleAtlasMargin(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeGrassAtlasMargin, 0, 7, Game().InGameDirectory().UserProfile().HeadlessAudio().Label("extended").Timeout(120))
{
    NativeGrassAtlasMargin(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeFloorCulling, 0, 4, Spec().Label("extended").Timeout(60)) { NativeFloorCulling(t.Case()); }
S2_TEST_CASES(NativeIntegerShadowDepth, 0, 18, Spec().Timeout(60)) { NativeIntegerShadowDepth(t.Case()); }
S2_TEST_CASES(NativeAllyCoverCache, 0, 1, Game().UserProfile().HeadlessAudio().Label("extended").Timeout(120))
{
    NativeAllyCoverCache(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeAllyRasterSafety, 0, 8, Game().UserProfile().HeadlessAudio().Label("extended").Timeout(120))
{
    NativeAllyRasterSafety(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeWoundedAIScared, 0, 17, Game().UserProfile().HeadlessAudio().Label("extended").Timeout(120))
{
    NativeWoundedAIScared(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeWoundedAIContacts, 0, 5, Game().UserProfile().HeadlessAudio().Label("extended").Timeout(120))
{
    NativeWoundedAIContacts(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeWoundedAIRetreat, 0, 7, Game().UserProfile().HeadlessAudio().Label("extended").Timeout(120))
{
    NativeWoundedAIRetreat(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeTooltipDelay, 0, 11, Game().DummyVideo().UserProfile().HeadlessAudio().Label("extended").Timeout(120))
{
    NativeTooltipDelay(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeMeleeReach, 0, 8, Game().UserProfile().HeadlessAudio().Label("extended").Timeout(120))
{
    MeleeReachPreview(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativePreviewRocketCover, 0, 1, Game().UserProfile().HeadlessAudio().Label("extended").Timeout(120))
{
    PreviewRocketCover(t.Database(),t.Resources(),t.Case());
}
S2_TEST(NativePreviewObjectLAN, Game().UserProfile().HeadlessAudio().Label("extended").Timeout(120))
{
    PreviewObjectWire(t.Database(),t.Resources());
}
S2_TEST_CASES(NativePreviewObjectFacing, 0, 1, Game().UserProfile().HeadlessAudio().Label("extended").Timeout(120))
{
    PreviewObjectFacing(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativePreviewCommandObject, 0, 1, Game().UserProfile().HeadlessAudio().Label("extended").Timeout(120))
{
    PreviewCommandObject(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativePreviewDispatch, 0, 5, Game().UserProfile().HeadlessAudio().Label("extended").Timeout(120))
{
    PreviewDispatch(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativePreviewFirstTurnLua, 0, 16, Game().UserProfile().HeadlessAudio().Label("extended").Timeout(120))
{
    PreviewFirstTurnLua(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeTileShotPreview, 0, 6, Game().UserProfile().HeadlessAudio().Label("extended").Timeout(120))
{
    TileShotPreview(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeTileCoverOrigin, 0, 4, Game().UserProfile().HeadlessAudio().Label("extended").Timeout(120))
{
    TileCoverOrigin(t.Database(),t.Resources(),t.Case());
}
S2_TEST(NativeLedgeRetreat, Game().UserProfile().HeadlessAudio().Label("extended").Timeout(120)) { NativeLedgeRetreat(t.Database(),t.Resources()); }
S2_TEST_CASES(NativeInactiveDoorTurn, 0, 4, Game().UserProfile().HeadlessAudio().Label("extended").Timeout(120))
{
    InactiveDoorTurn(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeMeleeSelectorPreview, 0, 1, Game().UserProfile().HeadlessAudio().Label("extended").Timeout(120))
{
    PreviewMeleeSelector(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeUnitFacingPreview, 0, 3, Game().UserProfile().HeadlessAudio().Label("extended").Timeout(120))
{
    PreviewUnitFacing(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeDirectedAttackPose, 0, 7, Game().UserProfile().HeadlessAudio().Label("extended").Timeout(120))
{
    NativeDirectedAttackPose(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeMeleePreviewHull, 0, 5, Game().UserProfile().HeadlessAudio().Label("extended").Timeout(120))
{
    NativeMeleePreviewHull(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeDeadPKSupport, 0, 6, Game().UserProfile().HeadlessAudio().Label("extended").Timeout(120))
{
    NativeDeadPKSupport(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeObjectHover, 0, 4, Game().UserProfile().HeadlessAudio().Label("extended").Label("native-display").Timeout(120))
{
    NativeObjectHoverAttack(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeSmoothRelocation, 0, 4, Game().UserProfile().HeadlessAudio().Label("extended").Timeout(120))
{
    NativeSmoothRelocation(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeUnitAwarePK, 0, 1, Game().UserProfile().HeadlessAudio().Label("extended").Timeout(120))
{
    NativeUnitAwarePKControl(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeUnitAwareWaypoint, 0, 3, Game().UserProfile().HeadlessAudio().Label("extended").Timeout(120))
{
    NativeUnitAwareWaypointPlacement(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeUnitAwareDeploy, 0, 1, Game().UserProfile().HeadlessAudio().Label("extended").Timeout(120))
{
    NativeUnitAwareDeployment(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeExplosiveClearance, 0, 7, Game().UserProfile().HeadlessAudio().Label("extended").Timeout(120))
{
    NativeExplosiveClearance(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeExplosiveGroups, 0, 6, Game().UserProfile().HeadlessAudio().Label("extended").Timeout(120))
{
    NativeExplosiveGroups(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeScenarioDefeat, 0, 2, Game().UserProfile().HeadlessAudio().Label("extended").Label("native-display").Timeout(120))
{
    NativeScenarioDefeat(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeMatchDefeat, 0, 2, Game().UserProfile().HeadlessAudio().Label("extended").Label("native-display").Timeout(120))
{
    NativeMatchDefeat(t.Database(),t.Resources(),t.Case());
}
S2_TEST(UpstreamCoverLegacyRayWire) { CoverLegacyRayWire(); }
S2_TEST_CASES(NativeAttackSession, 0, 4, Game().UserProfile().HeadlessAudio().Label("extended").Label("native-world").Timeout(120))
{
    NativeAttackSession(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeHeroDefeat, 0, 6, Game().UserProfile().HeadlessAudio().Label("extended").Label("native-display").Timeout(120))
{
    NativeHeroDefeat(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeHotseatEquipmentFlow, 0, 2, Game().UserProfile().HeadlessAudio().Label("extended").Label("native-display").Timeout(120))
{
    NativeHotseatEquipmentFlow(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeHotseatSetup, 0, 2, Game().UserProfile().HeadlessAudio().Label("extended").Label("native-display").Timeout(120))
{
    NativeHotseatSetup(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeAIMercAddPlayer, 0, 5, Game().UserProfile().HeadlessAudio().Label("extended").Timeout(120))
{
    NativeAIMercAddPlayer(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeGroupWaypoint, 0, 5, Game().UserProfile().HeadlessAudio().Label("extended").Timeout(120))
{
    NativeGroupWaypoint(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeWorldWaypointRoute, 0, 3, Game().UserProfile().HeadlessAudio().Label("extended").Timeout(120))
{
    NativeWorldWaypointRoute(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativePlacementReservations, 0, 6, Game().UserProfile().HeadlessAudio().Label("extended").Timeout(120))
{
    NativePlacementReservations(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeHealthKnockout, 0, 11, Game().UserProfile().HeadlessAudio().Label("extended").Timeout(120))
{
    NativeHealthKnockout(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeHealedDamage, 0, 4, Game().UserProfile().HeadlessAudio().Label("extended").Timeout(120))
{
    NativeHealedDamage(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeUnawareCritical, 0, 5, Game().UserProfile().HeadlessAudio().Label("extended").Timeout(120))
{
    NativeUnawareCritical(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeHealingPose, 0, 2, Game().UserProfile().HeadlessAudio().Label("extended").Timeout(180))
{
    NativeHealingPose(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeHeroSeven, 0, 2, Game().UserProfile().HeadlessAudio().Label("extended").Timeout(180))
{
    NativeHeroSeven(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeTemporaryCompanions, 0, 5, Game().UserProfile().HeadlessAudio().Label("extended").Timeout(180))
{
    NativeTemporaryCompanions(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeSubzoneTransition, 0, 2, Game().UserProfile().HeadlessAudio().Label("extended").Timeout(180))
{
    NativeSubzoneTransition(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeStorePassage, 0, 4, Game().UserProfile().HeadlessAudio().Label("extended").Timeout(120))
{
    NativeStorePassage(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeAuthoredPointLight, 0, 6, Game().UserProfile().HeadlessAudio().Label("extended").Label("native-display").Timeout(120))
{
    NativeAuthoredLight(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeFootSupport, 0, 6, Game().UserProfile().HeadlessAudio().Label("extended").Timeout(120))
{
    if(t.Case()<4)NativeFootSupport(t.Database(),t.Resources(),t.Case()); else NativeFootSupportProducer(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeCinematicFloorRange, 0, 2, Game().UserProfile().HeadlessAudio().Label("extended").Label("native-display").Timeout(120))
{
    NativeCinematicFloorRange(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeCameraFloorOwner, 0, 13, Game().UserProfile().HeadlessAudio().Label("extended").Label("native-display").Timeout(120))
{
    NativeCameraFloorOwner(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeCachedPointShadowFlag, 0, 7, Game().UserProfile().HeadlessAudio().Label("extended").Label("native-display").Timeout(120))
{
    NativeCachedPointShadowFlag(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeMenuIdleDemo, 0, 7, Game().UserProfile().HeadlessAudio().Label("extended").Label("native-display").Timeout(120))
{
    NativeMenuIdleDemo(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeAutoPlayPresentation, 0, 5, Game().UserProfile().HeadlessAudio().Label("extended").Label("native-display").Timeout(120))
{
    NativeAutoPlayPresentation(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeAutoPlayLifecycle, 0, 9, Game().UserProfile().HeadlessAudio().Label("extended").Label("native-display").Timeout(120))
{
    NativeAutoPlayLifecycle(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeAutoPlaySquads, 0, 1, Game().UserProfile().HeadlessAudio().Label("extended").Label("native-display").Timeout(120))
{
    NativeAutoPlaySquads(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeTooltipPlacement, 0, 19, Game().DummyVideo().UserProfile().HeadlessAudio().Label("extended").Timeout(120))
{
    NativeTooltipPlacement(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeAllyRayClassification, 0, 5, Game().UserProfile().HeadlessAudio().Label("extended").Timeout(120))
{
    NativeAllyRayClassification(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeAICoverDepth, 0, 7, Game().InGameDirectory().UserProfile().HeadlessAudio().Label("extended").Timeout(120))
{
    NativeAICoverDepth(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativePathWaveFlags, 0, 3, Game().InGameDirectory().UserProfile().HeadlessAudio().Label("extended").Timeout(120))
{
    NativePathWaveFlags(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeAIFlankWave, 0, 3, Game().InGameDirectory().UserProfile().HeadlessAudio().Label("extended").Timeout(120))
{
    NativeAIFlankWave(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeCoverWholeCenter, 0, 7, Game().InGameDirectory().Label("extended").Timeout(120))
{
    NativeCoverFramingPolicy(t.Database(),t.Resources(),t.Case(),false);
}
S2_TEST_CASES(NativeCoverProjectionExtent, 0, 5, Game().InGameDirectory().Label("extended").Timeout(120))
{
    NativeCoverFramingPolicy(t.Database(),t.Resources(),t.Case(),true);
}
S2_TEST_CASES(NativeCoverRangePolicy, 0, 7, Game().InGameDirectory().Label("extended").Timeout(120))
{
    NativeCoverRangePolicy(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeRPGOwnershipDamage, 0, 9, Game().InGameDirectory().Label("extended").Timeout(120))
{
    NativeRPGOwnershipDamage(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeRPGOwnershipAI, 0, 10, Game().InGameDirectory().Label("extended").Timeout(120))
{
    NativeRPGOwnershipAI(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeHeardAICamera, 0, 11, Game().InGameDirectory().Label("extended").Timeout(120))
{
    NativeHeardAICamera(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeHearingProbability, 0, 5, Database().InGameDirectory().Label("extended").Timeout(120))
{
    NativeHearingProbability(t.Database(),t.Case());
}
S2_TEST_CASES(NativeHearingPractice, 0, 3, Database().InGameDirectory().Label("extended").Timeout(120))
{
    NativeHearingPractice(t.Database(),t.Case());
}
S2_TEST_CASES(NativeMovementNoise, 0, 3, Game().InGameDirectory().Label("extended").Timeout(120))
{
    NativeMovementNoise(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativePKCollapse, 0, 6, Game().InGameDirectory().Label("extended").Timeout(120))
{
    NativePKCollapse(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativePKCorpseGate, 0, 3, Game().InGameDirectory().Label("extended").Timeout(120))
{
    NativePKCorpseGate(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativePKPilotExit, 0, 9, Game().InGameDirectory().Label("extended").Timeout(120))
{
    NativePKPilotExit(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativePKHideGate, 0, 7, Game().InGameDirectory().Label("extended").Timeout(120))
{
    NativePKHideGate(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeCameraFramingBridge, 0, 2, Game().InGameDirectory().Label("extended").Timeout(120))
{
    NativeCameraFramingBridge(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeContextModLinks, 0, 2, Game().InGameDirectory().UserProfile().HeadlessAudio().Label("extended").Timeout(120))
{
    NativeContextModLinks(t.Database(),t.Case());
}
S2_TEST_CASES(NativeContextTrap, 0, 3, Game().InGameDirectory().UserProfile().HeadlessAudio().Label("extended").Timeout(120))
{
    NativeContextTrap(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeCachedLightingPipeline, 0, 2, Game().InGameDirectory().UserProfile().HeadlessAudio().Label("extended").Label("native-display").Timeout(240))
{
    NativeCachedLightingPipeline(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeRuntimeInput, 0, 7, Game().InGameDirectory().UserProfile().HeadlessAudio().Label("extended").Timeout(120))
{
    NativeRuntimeInputSettings(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeDeferredTurns, 0, 8, Game().InGameDirectory().UserProfile().HeadlessAudio().Label("extended").Timeout(120))
{
    NativeDeferredTurns(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeLootHotseat, 0, 1, Game().InGameDirectory().UserProfile().HeadlessAudio().Label("extended").Timeout(120))
{
    NativeLootHotseat(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeSharedGlobals, 0, 6, Spec().Label("extended").Timeout(120)) { NativeSharedGlobals(t.Case()); }
S2_TEST_CASES(NativeLootRecords, 0, 7, Game().InGameDirectory().UserProfile().HeadlessAudio().Label("extended").Timeout(120))
{
    NativeLootRecords(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeInactiveSwap, 0, 7, Game().InGameDirectory().UserProfile().HeadlessAudio().Label("extended").Timeout(120))
{
    NativeInactiveSwap(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeContextSwap, 0, 6, Game().InGameDirectory().UserProfile().HeadlessAudio().Label("extended").Timeout(120))
{
    NativeContextSwap(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeContextEndTurn, 0, 4, Game().InGameDirectory().UserProfile().HeadlessAudio().Label("extended").Timeout(120))
{
    NativeContextEndTurn(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeContextClue, 0, 1, Game().InGameDirectory().UserProfile().HeadlessAudio().Label("extended").Timeout(120))
{
    NativeContextClue(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeFractionalUIPixels, 0, 17, Game().InGameDirectory().UserProfile().HeadlessAudio().Label("extended").Timeout(120))
{
    NativeFractionalUIPixels(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeAutomaticCameraPOI, 0, 8, Game().InGameDirectory().UserProfile().HeadlessAudio().Label("extended").Timeout(120))
{
    NativeAutomaticCameraPOI(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeAutomaticCameraFOV, 0, 5, Game().InGameDirectory().UserProfile().HeadlessAudio().Label("extended").Timeout(120))
{
    NativeAutomaticCameraFOV(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeAutomaticCameraFollowing, 0, 2, Game().InGameDirectory().UserProfile().HeadlessAudio().Label("extended").Timeout(120))
{
    NativeAutomaticCameraFollowing(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeAutomaticCameraMission, 0, 2, Game().InGameDirectory().UserProfile().HeadlessAudio().Label("extended").Timeout(120))
{
    NativeAutomaticCameraMission(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeCameraCandidate, 0, 7, Spec().InGameDirectory().Label("extended").Timeout(120)) { NativeCameraCandidate(t.Case()); }
S2_TEST_CASES(NativeCameraSloMoWindow, 0, 5, Game().InGameDirectory().Label("extended").Timeout(120))
{
    NativeCameraSloMoWindow(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeCameraFraming, 0, 9, Spec().InGameDirectory().Label("extended").Timeout(120)) { NativeCameraFraming(t.Case()); }
S2_TEST_CASES(NativeHeldGrenadePriority, 0, 8, Game().InGameDirectory().Label("extended").Timeout(120))
{
    NativeHeldGrenadePriority(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeGrenadeFuse, 0, 15, Game().InGameDirectory().Label("extended").Timeout(120))
{
    NativeGrenadeFuse(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeGrenadePhysics, 0, 14, Game().InGameDirectory().Label("extended").Timeout(120))
{
    NativeGrenadePhysics(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeSharedAccuracy, 21, 27, Game().InGameDirectory().Label("extended").Timeout(120))
{
    NativeSharedGrenadeAccuracy(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeSharedMeleeSkill, 0, 3, Database().InGameDirectory().Label("extended").Timeout(120))
{
    NativeSharedMeleeSkill(t.Database(),t.Case());
}
S2_TEST(NativeSharedAccuracy0, Database().InGameDirectory().Label("extended").Timeout(120)) { NativeSharedAccuracy(t.Database(),0); }
S2_TEST(NativeSharedAccuracy1, Database().InGameDirectory().Label("extended").Timeout(120)) { NativeSharedAccuracy(t.Database(),1); }
S2_TEST(NativeSharedAccuracy10, Database().InGameDirectory().Label("extended").Timeout(120)) { NativeSharedAccuracy(t.Database(),10); }
S2_TEST(NativeSharedAccuracy11, Database().InGameDirectory().Label("extended").Timeout(120)) { NativeSharedAccuracy(t.Database(),11); }
S2_TEST(NativeSharedAccuracy12, Database().InGameDirectory().Label("extended").Timeout(120)) { NativeSharedAccuracy(t.Database(),12); }
S2_TEST(NativeSharedAccuracy13, Database().InGameDirectory().Label("extended").Timeout(120)) { NativeSharedAccuracy(t.Database(),13); }
S2_TEST(NativeSharedAccuracy14, Database().InGameDirectory().Label("extended").Timeout(120)) { NativeSharedAccuracy(t.Database(),14); }
S2_TEST(NativeSharedAccuracy15, Database().InGameDirectory().Label("extended").Timeout(120)) { NativeSharedAccuracy(t.Database(),15); }
S2_TEST(NativeSharedAccuracy16, Database().InGameDirectory().Label("extended").Timeout(120)) { NativeSharedAccuracy(t.Database(),16); }
S2_TEST(NativeSharedAccuracy17, Database().InGameDirectory().Label("extended").Timeout(120)) { NativeSharedAccuracy(t.Database(),17); }
S2_TEST(NativeSharedAccuracy18, Database().InGameDirectory().Label("extended").Timeout(120)) { NativeSharedAccuracy(t.Database(),18); }
S2_TEST(NativeSharedAccuracy19, Database().InGameDirectory().Label("extended").Timeout(120)) { NativeSharedAccuracy(t.Database(),19); }
S2_TEST(NativeSharedAccuracy2, Database().InGameDirectory().Label("extended").Timeout(120)) { NativeSharedAccuracy(t.Database(),2); }
S2_TEST(NativeSharedAccuracy20, Database().InGameDirectory().Label("extended").Timeout(120)) { NativeSharedAccuracy(t.Database(),20); }
S2_TEST(NativeSharedAccuracy28, Database().InGameDirectory().Label("extended").Timeout(120)) { NativeSharedAccuracy(t.Database(),28); }
S2_TEST(NativeSharedAccuracy29, Database().InGameDirectory().Label("extended").Timeout(120)) { NativeSharedAccuracy(t.Database(),29); }
S2_TEST(NativeSharedAccuracy3, Database().InGameDirectory().Label("extended").Timeout(120)) { NativeSharedAccuracy(t.Database(),3); }
S2_TEST(NativeSharedAccuracy4, Database().InGameDirectory().Label("extended").Timeout(120)) { NativeSharedAccuracy(t.Database(),4); }
S2_TEST(NativeSharedAccuracy5, Database().InGameDirectory().Label("extended").Timeout(120)) { NativeSharedAccuracy(t.Database(),5); }
S2_TEST(NativeSharedAccuracy6, Database().InGameDirectory().Label("extended").Timeout(120)) { NativeSharedAccuracy(t.Database(),6); }
S2_TEST(NativeSharedAccuracy7, Database().InGameDirectory().Label("extended").Timeout(120)) { NativeSharedAccuracy(t.Database(),7); }
S2_TEST(NativeSharedAccuracy8, Database().InGameDirectory().Label("extended").Timeout(120)) { NativeSharedAccuracy(t.Database(),8); }
S2_TEST(NativeSharedAccuracy9, Database().InGameDirectory().Label("extended").Timeout(120)) { NativeSharedAccuracy(t.Database(),9); }
S2_TEST_CASES(NativeAccuracyMovementRange, 0, 9, Database().InGameDirectory().Label("extended").Timeout(120))
{
    NativeAccuracyMovementRange(t.Database(),t.Case());
}
S2_TEST_CASES(NativeExtraRoundAP, 0, 15, Database().InGameDirectory().Label("extended").Timeout(120)) { NativeExtraRoundAP(t.Database(),t.Case()); }
S2_TEST_CASES(NativeHidePractice, 0, 9, Game().InGameDirectory().Label("extended").Timeout(120))
{
    NativeHidePractice(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeMedicalEngineeringPractice, 0, 27, Database().InGameDirectory().Label("extended").Timeout(120))
{
    NativeMedicalEngineeringPractice(t.Database(),t.Case());
}
S2_TEST_CASES(NativeLearningPerkTraining, 0, 15, Database().InGameDirectory().Label("extended").Timeout(120))
{
    NativeLearningPerkTraining(t.Database(),t.Case());
}
S2_TEST_CASES(NativeAssociatedAttributeTraining, 0, 21, Database().InGameDirectory().Label("extended").Timeout(120))
{
    NativeAssociatedAttributeTraining(t.Database(),t.Case());
}
S2_TEST_CASES(NativeDynamicSkillRounding, 0, 15, Spec().InGameDirectory().Label("extended").Timeout(120)) { NativeDynamicSkillRounding(t.Case()); }
S2_TEST_CASES(NativeDynamicSkillUpgrade, 0, 15, Spec().InGameDirectory().Label("extended").Timeout(120)) { NativeDynamicSkillUpgrade(t.Case()); }
S2_TEST_CASES(NativeFractionalSkillTraining, 0, 23, Database().InGameDirectory().Label("extended").Timeout(120))
{
    NativeFractionalSkillTraining(t.Database(),t.Case());
}
S2_TEST_CASES(NativeUnhideBasePrecision, 0, 7, Game().InGameDirectory().Label("extended").Timeout(120))
{
    UnhideBasePrecision(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeDisarmTraps, 0, 15, Game().InGameDirectory().Label("extended").Timeout(120))
{
    DisarmTrapsPerk(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeClasslessPerk, 0, 6, Game().InGameDirectory().Label("extended").Timeout(120))
{
    ClasslessPerkQuery(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeDifficultTraps, 0, 15, Game().InGameDirectory().Label("extended").Timeout(120))
{
    DifficultTrapsPerk(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeZeroingBonus, 0, 14, Game().InGameDirectory().Label("extended").Timeout(120))
{
    ZeroingBonusPerk(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeBestShootingPose, 0, 10, Game().InGameDirectory().Label("extended").Timeout(120))
{
    BestShootingPosePerk(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativePerfectEngineeringTool, 0, 5, Game().InGameDirectory().Label("extended").Timeout(120))
{
    PerfectEngineeringToolEligibility(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeFirstTurnPenaltyPerk, 0, 5, Game().InGameDirectory().Label("extended").Timeout(120))
{
    FirstTurnPenaltyPerk(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeGrenadeUnitFirstTurn, 0, 3, Game().InGameDirectory().Label("extended").Timeout(120))
{
    GrenadeUnitFirstTurnInput(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeGrenadeThrowNight, 0, 2, Game().InGameDirectory().Label("extended").Timeout(120))
{
    GrenadeThrowNightInput(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeNightAIInputs, 0, 2, Game().InGameDirectory().Label("extended").Timeout(120))
{
    NightAIConstructorInputs(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeNightPreviewInputs, 0, 4, Game().InGameDirectory().Label("extended").Timeout(120))
{
    NightPreviewInputs(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeScriptGrenadeChance, 0, 6, Game().InGameDirectory().Label("extended").Timeout(120))
{
    ScriptGrenadeExplicitChance(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeVPDurationCountdown, 0, 8, Game().InGameDirectory().Label("extended").Timeout(120))
{
    VPBoostDurationCountdown(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeVPImmediateOverdose, 0, 6, Game().InGameDirectory().Label("extended").Timeout(120))
{
    VPBoostImmediateOverdose(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeDebugExplosionRouting, 0, 2, Game().InGameDirectory().Label("extended").Timeout(120))
{
    DebugExplosionRouting(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeClueDeathReserve, 0, 3, Game().InGameDirectory().Label("extended").Timeout(120))
{
    PersonClueCreation(t.Database(),t.Resources(),false,t.Case());
}
S2_TEST(NativeMainMenuVersionCaption, Game().InGameDirectory().UserProfile().Label("extended").Label("native-display").Timeout(120))
{
    MainMenuVersionCaption(t.Database(),t.Resources());
}
S2_TEST_CASES(NativeChapterPanzerkleinGate, 0, 6, Game().InGameDirectory().Label("extended").Label("native-display").Timeout(120))
{
    ChapterPanzerkleinGate(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeWeatherWorldPlacement, 0, 3, Game().InGameDirectory().Label("extended").Timeout(120))
{
    WeatherWorldPlacement(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeUnitPreviewShotOrigin, 0, 2, Game().InGameDirectory().Label("extended").Timeout(120))
{
    UnitPreviewShotOrigin(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeKnifeUnitPreview, 0, 5, Game().InGameDirectory().Label("extended").Timeout(120))
{
    KnifeUnitPreview(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeKnifeUnitDispatch, 0, 4, Game().InGameDirectory().Label("extended").Timeout(120))
{
    KnifeUnitDispatch(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeKnifeTimeRebase, 0, 3, Game().InGameDirectory().Label("extended").Timeout(120))
{
    KnifeTimeRebase(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeHiddenSkipBudget, 0, 3, Game().InGameDirectory().Label("extended").Timeout(120))
{
    HiddenSkipBudget(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeLocalizedLogStyle, 0, 2, Game().InGameDirectory().DummyVideo().Label("extended").Timeout(120))
{
    LocalizedLogStyle(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeCarrierAdmission, 0, 7, Game().InGameDirectory().Label("extended").Timeout(120))
{
    CorpseCarrierAdmission(t.Database(),t.Resources(),t.Case());
}
S2_TEST(NativeObjectAttackWorld10, Game().InGameDirectory().Label("extended").Timeout(120)) { ObjectSoundStage(t.Database(),t.Resources(),10); }
S2_TEST(NativeObjectAttackWorld11, Game().InGameDirectory().Label("extended").Timeout(120)) { ObjectSoundStage(t.Database(),t.Resources(),11); }
S2_TEST(NativeObjectAttackWorld8, Game().InGameDirectory().Label("extended").Timeout(120)) { ObjectSoundStage(t.Database(),t.Resources(),8); }
S2_TEST(NativeObjectAttackWorld9, Game().InGameDirectory().Label("extended").Timeout(120)) { ObjectSoundStage(t.Database(),t.Resources(),9); }
S2_TEST(NativeObjectSoundStage0, Game().InGameDirectory().Label("extended").Timeout(120)) { ObjectSoundStage(t.Database(),t.Resources(),0); }
S2_TEST(NativeObjectSoundStage1, Game().InGameDirectory().Label("extended").Timeout(120)) { ObjectSoundStage(t.Database(),t.Resources(),1); }
S2_TEST(NativeObjectSoundStage2, Game().InGameDirectory().Label("extended").Timeout(120)) { ObjectSoundStage(t.Database(),t.Resources(),2); }
S2_TEST(NativeObjectSoundStage3, Game().InGameDirectory().Label("extended").Timeout(120)) { ObjectSoundStage(t.Database(),t.Resources(),3); }
S2_TEST(NativeObjectSoundStage4, Game().InGameDirectory().Label("extended").Timeout(120)) { ObjectSoundStage(t.Database(),t.Resources(),4); }
S2_TEST(NativeObjectSoundStage5, Game().InGameDirectory().Label("extended").Timeout(120)) { ObjectSoundStage(t.Database(),t.Resources(),5); }
S2_TEST(NativeObjectSoundStage6, Game().InGameDirectory().Label("extended").Timeout(120)) { ObjectSoundStage(t.Database(),t.Resources(),6); }
S2_TEST(NativeObjectSoundStage7, Game().InGameDirectory().Label("extended").Timeout(120)) { ObjectSoundStage(t.Database(),t.Resources(),7); }
S2_TEST_CASES(NativeCorpseNullTaker, 0, 3, Game().InGameDirectory().Label("extended").Timeout(120))
{
    CorpseNullTaker(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeCorpseCancelState, 0, 3, Game().InGameDirectory().Label("extended").Timeout(120))
{
    CorpseCancelState(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeBackpackBone, 0, 4, Game().InGameDirectory().Label("extended").Timeout(120))
{
    BackpackBoneBinding(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeBindPlacesSeed, 0, 2, Game().InGameDirectory().Label("extended").Timeout(120))
{
    BindPlacesSeed(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeItemInitialFloor, 0, 8, Game().InGameDirectory().Label("extended").Timeout(120))
{
    ItemInitialFloorContact(t.Database(),t.Resources(),t.Case());
}
S2_TEST(NativeInactiveEncounter0_0, Game().InGameDirectory().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    InactiveRandomEncounter(t.Database(),t.Resources(),0,0);
}
S2_TEST(NativeInactiveEncounter0_1, Game().InGameDirectory().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    InactiveRandomEncounter(t.Database(),t.Resources(),0,1);
}
S2_TEST(NativeInactiveEncounter0_10, Game().InGameDirectory().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    InactiveRandomEncounter(t.Database(),t.Resources(),0,10);
}
S2_TEST(NativeInactiveEncounter0_11, Game().InGameDirectory().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    InactiveRandomEncounter(t.Database(),t.Resources(),0,11);
}
S2_TEST(NativeInactiveEncounter0_12, Game().InGameDirectory().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    InactiveRandomEncounter(t.Database(),t.Resources(),0,12);
}
S2_TEST(NativeInactiveEncounter0_13, Game().InGameDirectory().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    InactiveRandomEncounter(t.Database(),t.Resources(),0,13);
}
S2_TEST(NativeInactiveEncounter0_14, Game().InGameDirectory().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    InactiveRandomEncounter(t.Database(),t.Resources(),0,14);
}
S2_TEST(NativeInactiveEncounter0_15, Game().InGameDirectory().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    InactiveRandomEncounter(t.Database(),t.Resources(),0,15);
}
S2_TEST(NativeInactiveEncounter0_16, Game().InGameDirectory().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    InactiveRandomEncounter(t.Database(),t.Resources(),0,16);
}
S2_TEST(NativeInactiveEncounter0_17, Game().InGameDirectory().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    InactiveRandomEncounter(t.Database(),t.Resources(),0,17);
}
S2_TEST(NativeInactiveEncounter0_18, Game().InGameDirectory().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    InactiveRandomEncounter(t.Database(),t.Resources(),0,18);
}
S2_TEST(NativeInactiveEncounter0_19, Game().InGameDirectory().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    InactiveRandomEncounter(t.Database(),t.Resources(),0,19);
}
S2_TEST(NativeInactiveEncounter0_2, Game().InGameDirectory().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    InactiveRandomEncounter(t.Database(),t.Resources(),0,2);
}
S2_TEST(NativeInactiveEncounter0_20, Game().InGameDirectory().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    InactiveRandomEncounter(t.Database(),t.Resources(),0,20);
}
S2_TEST(NativeInactiveEncounter0_21, Game().InGameDirectory().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    InactiveRandomEncounter(t.Database(),t.Resources(),0,21);
}
S2_TEST(NativeInactiveEncounter0_22, Game().InGameDirectory().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    InactiveRandomEncounter(t.Database(),t.Resources(),0,22);
}
S2_TEST(NativeInactiveEncounter0_3, Game().InGameDirectory().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    InactiveRandomEncounter(t.Database(),t.Resources(),0,3);
}
S2_TEST(NativeInactiveEncounter0_4, Game().InGameDirectory().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    InactiveRandomEncounter(t.Database(),t.Resources(),0,4);
}
S2_TEST(NativeInactiveEncounter0_5, Game().InGameDirectory().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    InactiveRandomEncounter(t.Database(),t.Resources(),0,5);
}
S2_TEST(NativeInactiveEncounter0_6, Game().InGameDirectory().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    InactiveRandomEncounter(t.Database(),t.Resources(),0,6);
}
S2_TEST(NativeInactiveEncounter0_7, Game().InGameDirectory().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    InactiveRandomEncounter(t.Database(),t.Resources(),0,7);
}
S2_TEST(NativeInactiveEncounter0_8, Game().InGameDirectory().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    InactiveRandomEncounter(t.Database(),t.Resources(),0,8);
}
S2_TEST(NativeInactiveEncounter0_9, Game().InGameDirectory().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    InactiveRandomEncounter(t.Database(),t.Resources(),0,9);
}
S2_TEST(NativeInactiveEncounter1_0, Game().InGameDirectory().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    InactiveRandomEncounter(t.Database(),t.Resources(),1,0);
}
S2_TEST(NativeInactiveEncounter1_1, Game().InGameDirectory().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    InactiveRandomEncounter(t.Database(),t.Resources(),1,1);
}
S2_TEST(NativeInactiveEncounter1_10, Game().InGameDirectory().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    InactiveRandomEncounter(t.Database(),t.Resources(),1,10);
}
S2_TEST(NativeInactiveEncounter1_11, Game().InGameDirectory().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    InactiveRandomEncounter(t.Database(),t.Resources(),1,11);
}
S2_TEST(NativeInactiveEncounter1_12, Game().InGameDirectory().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    InactiveRandomEncounter(t.Database(),t.Resources(),1,12);
}
S2_TEST(NativeInactiveEncounter1_13, Game().InGameDirectory().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    InactiveRandomEncounter(t.Database(),t.Resources(),1,13);
}
S2_TEST(NativeInactiveEncounter1_14, Game().InGameDirectory().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    InactiveRandomEncounter(t.Database(),t.Resources(),1,14);
}
S2_TEST(NativeInactiveEncounter1_15, Game().InGameDirectory().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    InactiveRandomEncounter(t.Database(),t.Resources(),1,15);
}
S2_TEST(NativeInactiveEncounter1_16, Game().InGameDirectory().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    InactiveRandomEncounter(t.Database(),t.Resources(),1,16);
}
S2_TEST(NativeInactiveEncounter1_17, Game().InGameDirectory().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    InactiveRandomEncounter(t.Database(),t.Resources(),1,17);
}
S2_TEST(NativeInactiveEncounter1_18, Game().InGameDirectory().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    InactiveRandomEncounter(t.Database(),t.Resources(),1,18);
}
S2_TEST(NativeInactiveEncounter1_19, Game().InGameDirectory().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    InactiveRandomEncounter(t.Database(),t.Resources(),1,19);
}
S2_TEST(NativeInactiveEncounter1_2, Game().InGameDirectory().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    InactiveRandomEncounter(t.Database(),t.Resources(),1,2);
}
S2_TEST(NativeInactiveEncounter1_20, Game().InGameDirectory().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    InactiveRandomEncounter(t.Database(),t.Resources(),1,20);
}
S2_TEST(NativeInactiveEncounter1_21, Game().InGameDirectory().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    InactiveRandomEncounter(t.Database(),t.Resources(),1,21);
}
S2_TEST(NativeInactiveEncounter1_22, Game().InGameDirectory().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    InactiveRandomEncounter(t.Database(),t.Resources(),1,22);
}
S2_TEST(NativeInactiveEncounter1_3, Game().InGameDirectory().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    InactiveRandomEncounter(t.Database(),t.Resources(),1,3);
}
S2_TEST(NativeInactiveEncounter1_4, Game().InGameDirectory().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    InactiveRandomEncounter(t.Database(),t.Resources(),1,4);
}
S2_TEST(NativeInactiveEncounter1_5, Game().InGameDirectory().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    InactiveRandomEncounter(t.Database(),t.Resources(),1,5);
}
S2_TEST(NativeInactiveEncounter1_6, Game().InGameDirectory().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    InactiveRandomEncounter(t.Database(),t.Resources(),1,6);
}
S2_TEST(NativeInactiveEncounter1_7, Game().InGameDirectory().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    InactiveRandomEncounter(t.Database(),t.Resources(),1,7);
}
S2_TEST(NativeInactiveEncounter1_8, Game().InGameDirectory().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    InactiveRandomEncounter(t.Database(),t.Resources(),1,8);
}
S2_TEST(NativeInactiveEncounter1_9, Game().InGameDirectory().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    InactiveRandomEncounter(t.Database(),t.Resources(),1,9);
}
S2_TEST_CASES(NativeGlobalMapDesktop, 0, 9, Game().InGameDirectory().UserProfile().HeadlessAudio().Label("native-display").Label("extended").Timeout(120))
{
    GlobalMapDesktop(t.Database(),t.Resources(),t.Case());
}
S2_TEST(NativeGlobalMapScript0_0, Game().InGameDirectory().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    GlobalMapScriptLifecycle(t.Database(),t.Resources(),0,0);
}
S2_TEST(NativeGlobalMapScript0_1, Game().InGameDirectory().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    GlobalMapScriptLifecycle(t.Database(),t.Resources(),0,1);
}
S2_TEST(NativeGlobalMapScript0_2, Game().InGameDirectory().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    GlobalMapScriptLifecycle(t.Database(),t.Resources(),0,2);
}
S2_TEST(NativeGlobalMapScript0_3, Game().InGameDirectory().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    GlobalMapScriptLifecycle(t.Database(),t.Resources(),0,3);
}
S2_TEST(NativeGlobalMapScript0_4, Game().InGameDirectory().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    GlobalMapScriptLifecycle(t.Database(),t.Resources(),0,4);
}
S2_TEST(NativeGlobalMapScript0_5, Game().InGameDirectory().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    GlobalMapScriptLifecycle(t.Database(),t.Resources(),0,5);
}
S2_TEST(NativeGlobalMapScript0_6, Game().InGameDirectory().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    GlobalMapScriptLifecycle(t.Database(),t.Resources(),0,6);
}
S2_TEST(NativeGlobalMapScript1_0, Game().InGameDirectory().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    GlobalMapScriptLifecycle(t.Database(),t.Resources(),1,0);
}
S2_TEST(NativeGlobalMapScript1_1, Game().InGameDirectory().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    GlobalMapScriptLifecycle(t.Database(),t.Resources(),1,1);
}
S2_TEST(NativeGlobalMapScript1_2, Game().InGameDirectory().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    GlobalMapScriptLifecycle(t.Database(),t.Resources(),1,2);
}
S2_TEST(NativeGlobalMapScript1_3, Game().InGameDirectory().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    GlobalMapScriptLifecycle(t.Database(),t.Resources(),1,3);
}
S2_TEST(NativeGlobalMapScript1_4, Game().InGameDirectory().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    GlobalMapScriptLifecycle(t.Database(),t.Resources(),1,4);
}
S2_TEST(NativeGlobalMapScript1_5, Game().InGameDirectory().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    GlobalMapScriptLifecycle(t.Database(),t.Resources(),1,5);
}
S2_TEST(NativeGlobalMapScript1_6, Game().InGameDirectory().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    GlobalMapScriptLifecycle(t.Database(),t.Resources(),1,6);
}
S2_TEST(NativeWorldAIFlash0_0, Game().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    WorldAIFlash(t.Database(),t.Resources(),0,0);
}
S2_TEST(NativeWorldAIFlash0_1, Game().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    WorldAIFlash(t.Database(),t.Resources(),0,1);
}
S2_TEST(NativeWorldAIFlash0_2, Game().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    WorldAIFlash(t.Database(),t.Resources(),0,2);
}
S2_TEST(NativeWorldAIFlash0_3, Game().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    WorldAIFlash(t.Database(),t.Resources(),0,3);
}
S2_TEST(NativeWorldAIFlash0_4, Game().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    WorldAIFlash(t.Database(),t.Resources(),0,4);
}
S2_TEST(NativeWorldAIFlash1_0, Game().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    WorldAIFlash(t.Database(),t.Resources(),1,0);
}
S2_TEST(NativeWorldAIFlash1_4, Game().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    WorldAIFlash(t.Database(),t.Resources(),1,4);
}
S2_TEST(NativeWorldClue0_0, Game().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    WorldScriptClue(t.Database(),t.Resources(),0,0);
}
S2_TEST(NativeWorldClue0_1, Game().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    WorldScriptClue(t.Database(),t.Resources(),0,1);
}
S2_TEST(NativeWorldClue0_2, Game().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    WorldScriptClue(t.Database(),t.Resources(),0,2);
}
S2_TEST(NativeWorldClue1_0, Game().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    WorldScriptClue(t.Database(),t.Resources(),1,0);
}
S2_TEST(NativeWorldClue1_1, Game().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    WorldScriptClue(t.Database(),t.Resources(),1,1);
}
S2_TEST(NativeWorldClue1_2, Game().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    WorldScriptClue(t.Database(),t.Resources(),1,2);
}
S2_TEST(NativeWorldVideo0_0, Game().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    WorldScriptVideo(t.Database(),t.Resources(),0,0);
}
S2_TEST(NativeWorldVideo0_1, Game().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    WorldScriptVideo(t.Database(),t.Resources(),0,1);
}
S2_TEST(NativeWorldVideo0_2, Game().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    WorldScriptVideo(t.Database(),t.Resources(),0,2);
}
S2_TEST(NativeWorldVideo0_3, Game().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    WorldScriptVideo(t.Database(),t.Resources(),0,3);
}
S2_TEST(NativeWorldVideo0_4, Game().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    WorldScriptVideo(t.Database(),t.Resources(),0,4);
}
S2_TEST(NativeWorldVideo1_0, Game().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    WorldScriptVideo(t.Database(),t.Resources(),1,0);
}
S2_TEST(NativeWorldVideo1_1, Game().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    WorldScriptVideo(t.Database(),t.Resources(),1,1);
}
S2_TEST(NativeWorldVideo1_2, Game().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    WorldScriptVideo(t.Database(),t.Resources(),1,2);
}
S2_TEST(NativeWorldVideo1_3, Game().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    WorldScriptVideo(t.Database(),t.Resources(),1,3);
}
S2_TEST(NativeWorldVideo1_4, Game().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    WorldScriptVideo(t.Database(),t.Resources(),1,4);
}
S2_TEST(NativeWorldCameraLocator0_0, Game().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    WorldScriptCameraLocator(t.Database(),t.Resources(),0,0);
}
S2_TEST(NativeWorldCameraLocator0_1, Game().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    WorldScriptCameraLocator(t.Database(),t.Resources(),0,1);
}
S2_TEST(NativeWorldCameraLocator0_2, Game().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    WorldScriptCameraLocator(t.Database(),t.Resources(),0,2);
}
S2_TEST(NativeWorldCameraLocator0_3, Game().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    WorldScriptCameraLocator(t.Database(),t.Resources(),0,3);
}
S2_TEST(NativeWorldCameraLocator0_4, Game().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    WorldScriptCameraLocator(t.Database(),t.Resources(),0,4);
}
S2_TEST(NativeWorldCameraLocator0_5, Game().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    WorldScriptCameraLocator(t.Database(),t.Resources(),0,5);
}
S2_TEST(NativeWorldCameraLocator0_6, Game().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    WorldScriptCameraLocator(t.Database(),t.Resources(),0,6);
}
S2_TEST(NativeWorldCameraLocator0_7, Game().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    WorldScriptCameraLocator(t.Database(),t.Resources(),0,7);
}
S2_TEST(NativeWorldCameraLocator1_0, Game().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    WorldScriptCameraLocator(t.Database(),t.Resources(),1,0);
}
S2_TEST(NativeWorldCameraLocator1_1, Game().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    WorldScriptCameraLocator(t.Database(),t.Resources(),1,1);
}
S2_TEST(NativeWorldCameraLocator1_2, Game().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    WorldScriptCameraLocator(t.Database(),t.Resources(),1,2);
}
S2_TEST(NativeWorldCameraLocator1_3, Game().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    WorldScriptCameraLocator(t.Database(),t.Resources(),1,3);
}
S2_TEST(NativeWorldCameraLocator1_4, Game().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    WorldScriptCameraLocator(t.Database(),t.Resources(),1,4);
}
S2_TEST(NativeWorldCameraLocator1_5, Game().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    WorldScriptCameraLocator(t.Database(),t.Resources(),1,5);
}
S2_TEST(NativeWorldCameraLocator1_6, Game().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    WorldScriptCameraLocator(t.Database(),t.Resources(),1,6);
}
S2_TEST(NativeWorldCameraLocator1_7, Game().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    WorldScriptCameraLocator(t.Database(),t.Resources(),1,7);
}
S2_TEST(NativeWorldFloor0_0, Game().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    WorldScriptFloor(t.Database(),t.Resources(),0,0);
}
S2_TEST(NativeWorldFloor0_1, Game().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    WorldScriptFloor(t.Database(),t.Resources(),0,1);
}
S2_TEST(NativeWorldFloor0_2, Game().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    WorldScriptFloor(t.Database(),t.Resources(),0,2);
}
S2_TEST(NativeWorldFloor0_3, Game().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    WorldScriptFloor(t.Database(),t.Resources(),0,3);
}
S2_TEST(NativeWorldFloor0_4, Game().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    WorldScriptFloor(t.Database(),t.Resources(),0,4);
}
S2_TEST(NativeWorldFloor1_0, Game().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    WorldScriptFloor(t.Database(),t.Resources(),1,0);
}
S2_TEST(NativeWorldFloor1_1, Game().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    WorldScriptFloor(t.Database(),t.Resources(),1,1);
}
S2_TEST(NativeWorldFloor1_2, Game().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    WorldScriptFloor(t.Database(),t.Resources(),1,2);
}
S2_TEST(NativeWorldFloor1_3, Game().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    WorldScriptFloor(t.Database(),t.Resources(),1,3);
}
S2_TEST(NativeWorldFloor1_4, Game().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    WorldScriptFloor(t.Database(),t.Resources(),1,4);
}
S2_TEST(NativeWorldCameraLock0_0, Game().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    WorldScriptCameraLock(t.Database(),t.Resources(),0,0);
}
S2_TEST(NativeWorldCameraLock0_1, Game().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    WorldScriptCameraLock(t.Database(),t.Resources(),0,1);
}
S2_TEST(NativeWorldCameraLock0_2, Game().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    WorldScriptCameraLock(t.Database(),t.Resources(),0,2);
}
S2_TEST(NativeWorldCameraLock0_3, Game().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    WorldScriptCameraLock(t.Database(),t.Resources(),0,3);
}
S2_TEST(NativeWorldCameraLock1_0, Game().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    WorldScriptCameraLock(t.Database(),t.Resources(),1,0);
}
S2_TEST(NativeWorldCameraLock1_1, Game().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    WorldScriptCameraLock(t.Database(),t.Resources(),1,1);
}
S2_TEST(NativeWorldCameraLock1_2, Game().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    WorldScriptCameraLock(t.Database(),t.Resources(),1,2);
}
S2_TEST(NativeWorldCameraLock1_3, Game().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    WorldScriptCameraLock(t.Database(),t.Resources(),1,3);
}
S2_TEST(NativeWorldCameraClipping0_0, Game().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    WorldScriptCameraClipping(t.Database(),t.Resources(),0,0);
}
S2_TEST(NativeWorldCameraClipping0_1, Game().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    WorldScriptCameraClipping(t.Database(),t.Resources(),0,1);
}
S2_TEST(NativeWorldCameraClipping0_2, Game().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    WorldScriptCameraClipping(t.Database(),t.Resources(),0,2);
}
S2_TEST(NativeWorldCameraClipping1_0, Game().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    WorldScriptCameraClipping(t.Database(),t.Resources(),1,0);
}
S2_TEST(NativeWorldCameraClipping1_1, Game().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    WorldScriptCameraClipping(t.Database(),t.Resources(),1,1);
}
S2_TEST(NativeWorldCameraClipping1_2, Game().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    WorldScriptCameraClipping(t.Database(),t.Resources(),1,2);
}
S2_TEST(NativeWorldHints0_0, Game().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    WorldScriptHints(t.Database(),t.Resources(),0,0);
}
S2_TEST(NativeWorldHints0_1, Game().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    WorldScriptHints(t.Database(),t.Resources(),0,1);
}
S2_TEST(NativeWorldHints0_2, Game().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    WorldScriptHints(t.Database(),t.Resources(),0,2);
}
S2_TEST(NativeWorldHints0_3, Game().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    WorldScriptHints(t.Database(),t.Resources(),0,3);
}
S2_TEST(NativeWorldHints1_0, Game().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    WorldScriptHints(t.Database(),t.Resources(),1,0);
}
S2_TEST(NativeWorldHints1_1, Game().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    WorldScriptHints(t.Database(),t.Resources(),1,1);
}
S2_TEST(NativeWorldHints1_2, Game().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    WorldScriptHints(t.Database(),t.Resources(),1,2);
}
S2_TEST(NativeWorldHints1_3, Game().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    WorldScriptHints(t.Database(),t.Resources(),1,3);
}
S2_TEST(NativeWorldLighting0_0, Game().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    WorldScriptLighting(t.Database(),t.Resources(),0,0);
}
S2_TEST(NativeWorldLighting0_1, Game().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    WorldScriptLighting(t.Database(),t.Resources(),0,1);
}
S2_TEST(NativeWorldLighting0_2, Game().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    WorldScriptLighting(t.Database(),t.Resources(),0,2);
}
S2_TEST(NativeWorldLighting0_3, Game().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    WorldScriptLighting(t.Database(),t.Resources(),0,3);
}
S2_TEST(NativeWorldLighting0_4, Game().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    WorldScriptLighting(t.Database(),t.Resources(),0,4);
}
S2_TEST(NativeWorldLighting0_5, Game().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    WorldScriptLighting(t.Database(),t.Resources(),0,5);
}
S2_TEST(NativeWorldLighting1_0, Game().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    WorldScriptLighting(t.Database(),t.Resources(),1,0);
}
S2_TEST(NativeWorldLighting1_1, Game().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    WorldScriptLighting(t.Database(),t.Resources(),1,1);
}
S2_TEST(NativeWorldLighting1_2, Game().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    WorldScriptLighting(t.Database(),t.Resources(),1,2);
}
S2_TEST(NativeWorldLighting1_3, Game().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    WorldScriptLighting(t.Database(),t.Resources(),1,3);
}
S2_TEST(NativeWorldLighting1_4, Game().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    WorldScriptLighting(t.Database(),t.Resources(),1,4);
}
S2_TEST(NativeWorldLighting1_5, Game().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    WorldScriptLighting(t.Database(),t.Resources(),1,5);
}
S2_TEST_CASES(NativeScriptAmbientVariants, 0, 5, Game().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    ScriptAmbientVariants(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeScriptImmediateAmbient, 0, 4, Game().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    ScriptImmediateAmbient(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeScriptPlayEffect, 0, 4, Game().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    ScriptPlayEffect(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeScriptAmbientEffect, 0, 9, Game().UserProfile().Label("native-display").Label("extended").Timeout(120))
{
    ScriptAmbientEffect(t.Database(),t.Resources(),t.Case());
}
S2_TEST(NativeBackdropUIAudioOwnership, Game().HeadlessAudio().UserProfile().Label("native-display").Label("native-audio").Label("extended").Timeout(120))
{
    BackdropUIAudioOwnership(t.Database(),t.Resources());
}
S2_TEST_CASES(UpstreamMenuMusicPools, 0, 4, Game().HeadlessAudio().UserProfile().Label("native-display").Label("native-audio").Label("extended").Timeout(120))
{
    MenuMusicPools(t.Database(),t.Resources(),t.Case());
}
S2_TEST(NativeAudioOptionCheckboxes, Game().InGameDirectory().UserProfile().HeadlessAudio().Label("extended").Label("native-display").Label("native-audio"))
{
    AudioOptionCheckboxes(t.Database(),t.Resources());
}
S2_TEST(NativeAudioOptionCheckboxNotify, Game().InGameDirectory().UserProfile().HeadlessAudio().Label("extended").Label("native-display").Label("native-audio"))
{
    AudioOptionCheckboxes(t.Database(),t.Resources(),true);
}
S2_TEST(NativeAudioOptionDefaults, Game().InGameDirectory().UserProfile().HeadlessAudio().Label("extended").Label("native-display").Label("native-audio"))
{
    AudioOptionCheckboxes(t.Database(),t.Resources(),false,true);
}
S2_TEST(UpstreamLuaUnusedStackInitialization) { LuaUnusedStackInitialization(); }
S2_TEST(NativeInGameSaveButton, Game().InGameDirectory().UserProfile().Label("extended").Label("native-display"))
{
    InGameSaveButton(t.Database(),t.Resources());
}
S2_TEST(NativeInGameSaveShortcut, Game().InGameDirectory().UserProfile().Label("extended").Label("native-display"))
{
    InGameSaveButton(t.Database(),t.Resources(),true);
}
S2_TEST(NativeBackdropScriptSound3d, Game().HeadlessAudio().Label("extended").Label("native-display").Label("native-audio"))
{
    BackdropScriptAudio(t.Database(),t.Resources(),true);
}
S2_TEST(NativeChapterActiveScript, Game().Label("extended").Label("native-display")) { ChapterActiveScript(t.Database(),t.Resources()); }
S2_TEST(NativeChapterActiveCommand1, Game().Label("extended").Label("native-display")) { ChapterActiveScript(t.Database(),t.Resources(),1); }
S2_TEST(NativeChapterActiveCommand2, Game().Label("extended").Label("native-display")) { ChapterActiveScript(t.Database(),t.Resources(),2); }
S2_TEST(NativeChapterActiveCommand3, Game().Label("extended").Label("native-display")) { ChapterActiveScript(t.Database(),t.Resources(),3); }
S2_TEST(NativeChapterActiveCommand4, Game().Label("extended").Label("native-display")) { ChapterActiveScript(t.Database(),t.Resources(),4); }
S2_TEST(NativeChapterActiveCommand5, Game().Label("extended").Label("native-display")) { ChapterActiveScript(t.Database(),t.Resources(),5); }
S2_TEST(NativeChapterScriptSound6, Game().HeadlessAudio().Label("extended").Label("native-display").Label("native-audio"))
{
    ChapterActiveScript(t.Database(),t.Resources(),6);
}
S2_TEST(NativeChapterScriptSound7, Game().HeadlessAudio().Label("extended").Label("native-display").Label("native-audio"))
{
    ChapterActiveScript(t.Database(),t.Resources(),7);
}
S2_TEST(NativeChapterScriptSound8, Game().HeadlessAudio().Label("extended").Label("native-display").Label("native-audio"))
{
    ChapterActiveScript(t.Database(),t.Resources(),8);
}
S2_TEST(NativeChapterScriptSound9, Game().HeadlessAudio().Label("extended").Label("native-display").Label("native-audio"))
{
    ChapterActiveScript(t.Database(),t.Resources(),9);
}
S2_TEST(UpstreamChapterClockStep, Game()) { ChapterClockStep(t.Database(),t.Resources(),t.Fixture("chapter-before-world-init.bin")); }
S2_TEST(UpstreamLegacyChapterWorldMigration, Game())
{
    LegacyChapterWorldMigration(t.Database(),t.Resources(),t.Fixture("chapter-before-world-init.bin"));
}
S2_TEST(UpstreamChapterFocusAudio, Game().HeadlessAudio().Label("native-audio")) { ChapterFocusAudio(t.Database(),t.Resources()); }
S2_TEST(UpstreamChapterScriptInitialization, Game()) { ChapterScriptInitialization(t.Database(),t.Resources()); }
S2_TEST(UpstreamChapterWorldGraph, Game()) { ChapterWorldGraph(t.Database(),t.Resources()); }
S2_TEST(UpstreamGlobalSectorDescription, Game()) { GlobalSectorDescription(t.Database(),t.Resources()); }
S2_TEST(UpstreamGlobalMapReturnDestination, Game().InGameDirectory().Timeout(60)) { GlobalMapReturnDestination(t.Database(),t.Resources()); }
S2_TEST(UpstreamGlobalMapMissingRecord, Game()) { GlobalMapReturnDestination(t.Database(),t.Resources(),true); }
S2_TEST(UpstreamFailedGlobalMapChapterReturn, Game()) { GlobalMapReturnDestination(t.Database(),t.Resources(),true,true); }
S2_TEST(UpstreamChapterTeamMarkerToolTip, Game()) { ChapterTeamMarkerToolTip(t.Database(),t.Resources()); }
S2_TEST(UpstreamChapterMarkerToolTipTransitions, Game()) { ChapterTeamMarkerToolTip(t.Database(),t.Resources(),true); }
S2_TEST(UpstreamChapterExitMarkerHint, Game()) { ChapterTeamMarkerToolTip(t.Database(),t.Resources(),2); }
S2_TEST(UpstreamForcedToolTargetingEntry, Database()) { ForcedToolTargetingEntry(t.Database()); }
S2_TEST(UpstreamToolTargetingCursorRefresh, Database()) { ToolTargetingCursorRefresh(t.Database()); }
S2_TEST(UpstreamSoundMixerClockCatchUp, Spec().HeadlessAudio()) { SoundMixerClockCatchUp(); }
S2_TEST(UpstreamFirstRenderSoundClock, Spec().HeadlessAudio()) { FirstRenderSoundClock(); }
S2_TEST(UpstreamHotseatOpponentVisibility) { HotseatOpponentVisibility(); }
S2_TEST(UpstreamRestoredClueCloseNotification) { RestoredClueCloseNotification(); }
S2_TEST(UpstreamHitLabelColourHuman, Game().InGameDirectory().Timeout(60)) { RejectedHitLabelText(t.Database(),t.Resources(),0); }
S2_TEST(UpstreamHitLabelColourPK, Game().InGameDirectory().Timeout(60)) { RejectedHitLabelText(t.Database(),t.Resources(),1); }
S2_TEST(UpstreamRejectedHitLabelText, Game()) { RejectedHitLabelText(t.Database(),t.Resources()); }
S2_TEST(UpstreamOversizedTooltipPosition, Game().DummyVideo()) { OversizedTooltipPosition(t.Database(),t.Resources()); }
S2_TEST(UpstreamScaledEditTextLayout, Spec().DummyVideo()) { ScaledEditTextLayout(); }
S2_TEST(UpstreamLongBurstVoiceDonor, Game()) { LongBurstVoiceDonor(t.Database(),t.Resources()); }
S2_TEST(UpstreamFreshClueWaitRelease, Game()) { FreshClueWaitRelease(t.Database(),t.Resources()); }
S2_TEST(UpstreamMissionSoundGameClock) { MissionSoundGameClock(); }
S2_TEST(UpstreamDelayedSoundEffectAge, Database().HeadlessAudio().Label("native-audio")) { DelayedSoundEffectAge(t.Database()); }
S2_TEST(UpstreamInfiniteSoundEffectLoop, Database().HeadlessAudio().Label("native-audio")) { DelayedSoundEffectAge(t.Database(),true); }
S2_TEST(UpstreamLateLoopingSoundOffset, Spec().HeadlessAudio().Label("native-audio")) { LateLoopingSoundOffset(); }
S2_TEST(UpstreamSound2DEnding, Spec().HeadlessAudio().Label("native-audio")) { Sound2DEnding(); }
S2_TEST(UpstreamReleasedSoundChannelCleanup, Spec().HeadlessAudio().Label("native-audio")) { ReleasedSoundChannelCleanup(); }
S2_TEST(UpstreamFailedSoundChannelLifetime, Spec().HeadlessAudio().Label("native-audio")) { FailedSoundChannelLifetime(); }
S2_TEST(UpstreamHeadlessMusicStream, Spec().HeadlessAudio().UserProfile().Label("native-audio")) { HeadlessMusicStream(); }
S2_TEST(UpstreamTracklessSceneMusic, Spec().HeadlessAudio().UserProfile().Label("native-audio").Timeout(15)) { TracklessSceneMusicContinuity(); }
S2_TEST(UpstreamReloadedMusicRecord, Spec().HeadlessAudio().UserProfile().Label("native-audio")) { ReloadedMusicRecordContinuity(); }
S2_TEST(UpstreamExitMenuConfirmation, Game().InGameDirectory().Timeout(60)) { ExitMenuConfirmation(t.Database(),t.Resources()); }
S2_TEST(UpstreamSuppliedDefeatScreenshot, Game().InGameDirectory().Timeout(60)) { SuppliedMenuScreenshot(t.Database(),t.Resources(),true); }
S2_TEST(UpstreamSuppliedOptionsScreenshot, Game().InGameDirectory().Timeout(60)) { SuppliedMenuScreenshot(t.Database(),t.Resources()); }
S2_TEST(UpstreamNewLayerCompactSave) { NewLayerCompactSave(); }
S2_TEST(UpstreamUnsupportedNavigationBake, Game().InGameDirectory().Timeout(60)) { UnsupportedNavigationBake(t.Database(), t.Resources()); }
S2_TEST(UpstreamScriptedUnconsciousEnemy, Game().InGameDirectory().Timeout(60)) { ScriptedEnemyDeath(t.Database(),t.Resources(),true); }
S2_TEST(UpstreamScriptedEnemyDeath, Game().InGameDirectory().Timeout(60)) { ScriptedEnemyDeath(t.Database(),t.Resources()); }
S2_TEST(UpstreamEmptyPassageExit, Game().InGameDirectory().Timeout(60)) { ScriptedPassageTransition(t.Database(),t.Resources(),true); }
S2_TEST(UpstreamPassagePreviewPartyFar, Game()) { PassagePreview(t.Database(),t.Resources(),0); }
S2_TEST(UpstreamPassagePreviewPartyNear, Game()) { PassagePreview(t.Database(),t.Resources(),1); }
S2_TEST(UpstreamPassagePreviewActorFar, Game()) { PassagePreview(t.Database(),t.Resources(),2); }
S2_TEST(UpstreamPassagePreviewSplitExits, Game()) { PassagePreview(t.Database(),t.Resources(),3); }
S2_TEST(UpstreamPassagePreviewAlternateExit, Game()) { PassagePreview(t.Database(),t.Resources(),4); }
S2_TEST(UpstreamPassagePreviewUnconscious, Game()) { PassagePreview(t.Database(),t.Resources(),5); }
S2_TEST(UpstreamPassagePreviewDead, Game()) { PassagePreview(t.Database(),t.Resources(),6); }
S2_TEST(UpstreamPassagePreviewForced, Game()) { PassagePreview(t.Database(),t.Resources(),7); }
S2_TEST(UpstreamPassagePreviewOtherOwner, Game()) { PassagePreview(t.Database(),t.Resources(),8); }
S2_TEST(UpstreamPassagePreviewNoZone, Game()) { PassagePreview(t.Database(),t.Resources(),9); }
S2_TEST(UpstreamPassagePreviewUnregistered, Game()) { PassagePreview(t.Database(),t.Resources(),10); }
S2_TEST(UpstreamPassagePreviewNoTarget, Game()) { PassagePreview(t.Database(),t.Resources(),11); }
S2_TEST(UpstreamScriptedPassageTransition, Game().InGameDirectory().Timeout(60)) { ScriptedPassageTransition(t.Database(),t.Resources()); }
S2_TEST(UpstreamFlyingAttackQueue, Game().InGameDirectory().Timeout(60)) { FlyingAttackQueue(t.Database(),t.Resources()); }
S2_TEST(UpstreamSimplePoseFacingPreference) { SimplePoseFacingPreference(); }
S2_TEST(UpstreamGroundPassabilityPrecedence) { GroundPassabilityPrecedence(); }
S2_TEST(UpstreamLadderPassabilityLayerBounds) { LadderPassabilityLayerBounds(); }
S2_TEST(UpstreamLadderPassabilityFacing) { LadderPassabilityFacing(); }
S2_TEST(UpstreamAnchorPassability) { AnchorPassability(); }
S2_TEST(UpstreamSimpleCrossLayerPoseEntry) { SimpleCrossLayerPoseEntry(); }
S2_TEST(UpstreamIsolatedSourceAliasVector) { NavigationAliasDestinations(false,true); }
S2_TEST(UpstreamIsolatedSourceAliasArray) { NavigationAliasDestinations(true,true); }
S2_TEST(UpstreamDoorCreationFlagsOrdinaryMap810, Game()) { DoorCreationFlags(t.Database(),t.Resources(),0); }
S2_TEST(UpstreamDoorCreationFlagsOrdinaryMap4517, Game()) { DoorCreationFlags(t.Database(),t.Resources(),1); }
S2_TEST(UpstreamDoorCreationFlagsChestMap4517, Game()) { DoorCreationFlags(t.Database(),t.Resources(),2); }
S2_TEST(UpstreamTerrainReductionPassability, Game()) { TerrainReduction(t.Database(),t.Resources(),0); }
S2_TEST(UpstreamTerrainReductionNormalSort, Game()) { TerrainReduction(t.Database(),t.Resources(),1); }
S2_TEST(UpstreamTerrainReductionNoSort, Game()) { TerrainReduction(t.Database(),t.Resources(),2); }
S2_TEST(UpstreamTerrainReductionLadderMap, Game()) { TerrainReduction(t.Database(),t.Resources(),3); }
S2_TEST(UpstreamLayerMergeEmptyOther) { MovementLayerMerge(0); }
S2_TEST(UpstreamLayerMergeDisconnectedCurrent) { MovementLayerMerge(1); }
S2_TEST(UpstreamLayerMergeDisconnectedOther) { MovementLayerMerge(2); }
S2_TEST(UpstreamLayerMergeConnected) { MovementLayerMerge(3); }
S2_TEST(UpstreamLayerMergeFirstHC) { MovementLayerMerge(4); }
S2_TEST(UpstreamLayerMergeOtherHC) { MovementLayerMerge(5); }
S2_TEST(UpstreamLayerMergeHeight) { MovementLayerMerge(6); }
S2_TEST(UpstreamLayerMergeDisplacement) { MovementLayerMerge(7); }
S2_TEST(UpstreamLayerMergeEmptyCurrent) { MovementLayerMerge(8); }
S2_TEST(UpstreamIsolatedMovementCell) { IsolatedMovementCell(); }
S2_TEST(UpstreamNavigationAliasVector) { NavigationAliasDestinations(false); }
S2_TEST(UpstreamNavigationAliasArray) { NavigationAliasDestinations(true); }
S2_TEST(UpstreamFlyingDynamicLocks) { FlyingDynamicLocks(); }
S2_TEST(UpstreamArrivedRetreatReactionLifetime, Game()) { ArrivedRetreatReactionLifetime(t.Database(),t.Resources()); }
S2_TEST(UpstreamArrivedRetreatCompletion, Game().InGameDirectory().Timeout(60)) { ArrivedRetreatCompletion(t.Database(), t.Resources()); }
S2_TEST(UpstreamFinishedAILogicRetirement, Game().InGameDirectory().Timeout(60)) { FinishedAILogicRetirement(t.Database(), t.Resources()); }
S2_TEST(UpstreamBeginTurnLiveWatcher, Game().InGameDirectory().Timeout(60)) { BeginTurnLiveContacts(t.Database(), t.Resources(), true); }
S2_TEST(UpstreamBeginTurnLiveEnemy, Game().InGameDirectory().Timeout(60)) { BeginTurnLiveContacts(t.Database(), t.Resources(), false); }
S2_TEST(UpstreamCombatChooserContext, Game().InGameDirectory().Timeout(60)) { CombatChooserContext(t.Database(), t.Resources()); }
S2_TEST(UpstreamLiveAIPosition, Game().InGameDirectory().Timeout(60)) { LiveAIPosition(t.Database(), t.Resources(), false); }
S2_TEST(UpstreamLiveAIUnitPosition, Game().InGameDirectory().Timeout(60)) { LiveAIPosition(t.Database(), t.Resources(), true); }
S2_TEST(UpstreamMountedAILogCommands) { MountedAILogCommands(); }
S2_TEST(UpstreamRemovedPlayerAIRosters, Game().InGameDirectory().Timeout(60)) { RemovedPlayerAIRosters(t.Database(), t.Resources()); }
S2_TEST(UpstreamRemovedPlayerAcks, Game().InGameDirectory().Timeout(60)) { RemovedPlayerFootprints(t.Database(), t.Resources(), true); }
S2_TEST(UpstreamRemovedPlayerFootprints, Game().InGameDirectory().Timeout(60)) { RemovedPlayerFootprints(t.Database(), t.Resources()); }
S2_TEST(UpstreamEmptyBulletRetirement, Game().InGameDirectory().Timeout(60)) { EmptyBulletConstruction(t.Database(), t.Resources(), true); }
S2_TEST(UpstreamBulletNearestSingle, Game().InGameDirectory().Timeout(60)) { BulletNearestTarget(t.Database(),t.Resources(),0); }
S2_TEST(UpstreamBulletNearestMultiple, Game().InGameDirectory().Timeout(60)) { BulletNearestTarget(t.Database(),t.Resources(),1); }
S2_TEST(UpstreamBulletNearestVisualBeforeHit, Game().InGameDirectory().Timeout(60)) { BulletNearestTarget(t.Database(),t.Resources(),2); }
S2_TEST(UpstreamBulletNearestRetained, Game().InGameDirectory().Timeout(60)) { BulletNearestTarget(t.Database(),t.Resources(),3); }
S2_TEST(UpstreamBulletNearestVisualOnly, Game().InGameDirectory().Timeout(60)) { BulletNearestTarget(t.Database(),t.Resources(),4); }
S2_TEST(UpstreamEmptyBulletConstruction, Game().InGameDirectory().Timeout(60)) { EmptyBulletConstruction(t.Database(), t.Resources()); }
S2_TEST(UpstreamHiddenUnitTint, Game().InGameDirectory().Timeout(60)) { HiddenUnitTint(t.Database(), t.Resources()); }
S2_TEST(UpstreamLivingUnitFloorRefresh, Game().InGameDirectory().Timeout(60)) { LivingUnitFloorRefresh(t.Database(), t.Resources()); }
S2_TEST(UpstreamAICoverProjectionAIUnitSliver, Game().InGameDirectory().Timeout(60)) { AICoverProjection(t.Database(),t.Resources(),0); }
S2_TEST(UpstreamAICoverProjectionAIUnitNear, Game().InGameDirectory().Timeout(60)) { AICoverProjection(t.Database(),t.Resources(),1); }
S2_TEST(UpstreamAICoverProjectionHumanUnitSliver, Game().InGameDirectory().Timeout(60)) { AICoverProjection(t.Database(),t.Resources(),2); }
S2_TEST(UpstreamAICoverProjectionHumanUnitNear, Game().InGameDirectory().Timeout(60)) { AICoverProjection(t.Database(),t.Resources(),3); }
S2_TEST(UpstreamAICoverProjectionTileSliverAlly, Game().InGameDirectory().Timeout(60)) { AICoverProjection(t.Database(),t.Resources(),4); }
S2_TEST(UpstreamAICoverProjectionTileFarAlly, Game().InGameDirectory().Timeout(60)) { AICoverProjection(t.Database(),t.Resources(),5); }
S2_TEST(UpstreamAICoverProjectionTileNearAlly, Game().InGameDirectory().Timeout(60)) { AICoverProjection(t.Database(),t.Resources(),6); }
S2_TEST(UpstreamAICoverProjectionPKUnitNear, Game().InGameDirectory().Timeout(60)) { AICoverProjection(t.Database(),t.Resources(),7); }
S2_TEST(UpstreamAICoverMaskAIItemMuzzle, Game().InGameDirectory().Timeout(60)) { AICoverMask(t.Database(),t.Resources(),0); }
S2_TEST(UpstreamAICoverMaskAIPassOnly, Game().InGameDirectory().Timeout(60)) { AICoverMask(t.Database(),t.Resources(),1); }
S2_TEST(UpstreamAICoverMaskAIItemOnly, Game().InGameDirectory().Timeout(60)) { AICoverMask(t.Database(),t.Resources(),2); }
S2_TEST(UpstreamAICoverMaskAIFragmentOnly, Game().InGameDirectory().Timeout(60)) { AICoverMask(t.Database(),t.Resources(),3); }
S2_TEST(UpstreamAICoverMaskPreviewHighItemMuzzle, Game().InGameDirectory().Timeout(60)) { AICoverMask(t.Database(),t.Resources(),4); }
S2_TEST(UpstreamAICoverMaskPreviewHighPassOnly, Game().InGameDirectory().Timeout(60)) { AICoverMask(t.Database(),t.Resources(),5); }
S2_TEST(UpstreamAICoverMaskPreviewHighItemOnly, Game().InGameDirectory().Timeout(60)) { AICoverMask(t.Database(),t.Resources(),6); }
S2_TEST(UpstreamAICoverMaskPreviewHighFragmentOnly, Game().InGameDirectory().Timeout(60)) { AICoverMask(t.Database(),t.Resources(),7); }
S2_TEST(UpstreamAICoverMaskPreviewLowItemMuzzle, Game().InGameDirectory().Timeout(60)) { AICoverMask(t.Database(),t.Resources(),8); }
S2_TEST(UpstreamAICoverMaskPreviewLowPassOnly, Game().InGameDirectory().Timeout(60)) { AICoverMask(t.Database(),t.Resources(),9); }
S2_TEST(UpstreamAICoverMaskPreviewLowItemOnly, Game().InGameDirectory().Timeout(60)) { AICoverMask(t.Database(),t.Resources(),10); }
S2_TEST(UpstreamAICoverMaskPreviewLowFragmentOnly, Game().InGameDirectory().Timeout(60)) { AICoverMask(t.Database(),t.Resources(),11); }
S2_TEST(UpstreamAICoverMaskAIIgnoredMuzzle, Game().InGameDirectory().Timeout(60)) { AICoverMask(t.Database(),t.Resources(),12); }
S2_TEST(UpstreamAICoverMaskPreviewLowFarMuzzle, Game().InGameDirectory().Timeout(60)) { AICoverMask(t.Database(),t.Resources(),13); }
S2_TEST(UpstreamAICoverNativeFragmentParity, Game().InGameDirectory().Timeout(60)) { AICoverNativeFragmentParity(t.Database(),t.Resources()); }
S2_TEST(UpstreamAIToHitWeaponArmedShooterEmptyTarget, Game().InGameDirectory().Timeout(60)) { AIToHitWeaponOwner(t.Database(),t.Resources(),0); }
S2_TEST(UpstreamAIToHitWeaponEmptyShooterArmedTarget, Game().InGameDirectory().Timeout(60)) { AIToHitWeaponOwner(t.Database(),t.Resources(),1); }
S2_TEST(UpstreamAIToHitWeaponBothArmed, Game().InGameDirectory().Timeout(60)) { AIToHitWeaponOwner(t.Database(),t.Resources(),2); }
S2_TEST(UpstreamAIToHitWeaponBothEmpty, Game().InGameDirectory().Timeout(60)) { AIToHitWeaponOwner(t.Database(),t.Resources(),3); }
S2_TEST(UpstreamAIToHitTargetNullArmed, Game().InGameDirectory().Timeout(60)) { AIToHitTargetValidity(t.Database(),t.Resources(),0); }
S2_TEST(UpstreamAIToHitTargetInvalidArmed, Game().InGameDirectory().Timeout(60)) { AIToHitTargetValidity(t.Database(),t.Resources(),1); }
S2_TEST(UpstreamAIToHitTargetNullEmpty, Game().InGameDirectory().Timeout(60)) { AIToHitTargetValidity(t.Database(),t.Resources(),2); }
S2_TEST(UpstreamAIToHitTargetValidControl, Game().InGameDirectory().Timeout(60)) { AIToHitTargetValidity(t.Database(),t.Resources(),3); }
S2_TEST(UpstreamAIToHitTargetInvalidEmpty, Game().InGameDirectory().Timeout(60)) { AIToHitTargetValidity(t.Database(),t.Resources(),4); }
S2_TEST(UpstreamAIToHitServerNullArmed, Game().InGameDirectory().Timeout(60)) { AIToHitServerValidity(t.Database(),t.Resources(),0); }
S2_TEST(UpstreamAIToHitServerInvalidArmed, Game().InGameDirectory().Timeout(60)) { AIToHitServerValidity(t.Database(),t.Resources(),1); }
S2_TEST(UpstreamAIToHitServerValidControl, Game().InGameDirectory().Timeout(60)) { AIToHitServerValidity(t.Database(),t.Resources(),2); }
S2_TEST(UpstreamAIToHitServerNullEmpty, Game().InGameDirectory().Timeout(60)) { AIToHitServerValidity(t.Database(),t.Resources(),3); }
S2_TEST(UpstreamAIToHitServerInvalidEmpty, Game().InGameDirectory().Timeout(60)) { AIToHitServerValidity(t.Database(),t.Resources(),4); }
S2_TEST(UpstreamAICoverPrecisionQueryRatio, Game().InGameDirectory().Timeout(60)) { AICoverPrecision(t.Database(),t.Resources(),0); }
S2_TEST(UpstreamAICoverPrecisionConstructorFractional, Game().InGameDirectory().Timeout(60)) { AICoverPrecision(t.Database(),t.Resources(),1); }
S2_TEST(UpstreamAICoverPrecisionConstructorInteger, Game().InGameDirectory().Timeout(60)) { AICoverPrecision(t.Database(),t.Resources(),2); }
S2_TEST(UpstreamAICoverPrecisionConstructorZero, Game().InGameDirectory().Timeout(60)) { AICoverPrecision(t.Database(),t.Resources(),3); }
S2_TEST(UpstreamAICoverPrecisionPrediction, Game().InGameDirectory().Timeout(60)) { AICoverPrecision(t.Database(),t.Resources(),4); }
S2_TEST(UpstreamAICoverPrecisionConstructorOpen, Game().InGameDirectory().Timeout(60)) { AICoverPrecision(t.Database(),t.Resources(),5); }
S2_TEST(UpstreamAIFirstIncapacitationDeath, Game().InGameDirectory().Timeout(60)) { AIFirstIncapacitation(t.Database(),t.Resources(),0); }
S2_TEST(UpstreamAIFirstIncapacitationUnconscious, Game().InGameDirectory().Timeout(60)) { AIFirstIncapacitation(t.Database(),t.Resources(),1); }
S2_TEST(UpstreamAIFirstIncapacitationNonlethal, Game().InGameDirectory().Timeout(60)) { AIFirstIncapacitation(t.Database(),t.Resources(),2); }
S2_TEST(UpstreamAIFirstIncapacitationBlocked, Game().InGameDirectory().Timeout(60)) { AIFirstIncapacitation(t.Database(),t.Resources(),3); }
S2_TEST(UpstreamAIFirstIncapacitationAnonymous, Game().InGameDirectory().Timeout(60)) { AIFirstIncapacitation(t.Database(),t.Resources(),4); }
S2_TEST(UpstreamAIFirstIncapacitationRepeatDead, Game().InGameDirectory().Timeout(60)) { AIFirstIncapacitation(t.Database(),t.Resources(),5); }
S2_TEST(UpstreamAIFirstIncapacitationFinishUnconscious, Game().InGameDirectory().Timeout(60))
{
    AIFirstIncapacitation(t.Database(),t.Resources(),6);
}
S2_TEST(UpstreamAIFirstIncapacitationCorpseEvent, Game().InGameDirectory().Timeout(60)) { AIFirstIncapacitation(t.Database(),t.Resources(),7); }
S2_TEST(UpstreamScenarioDiscoveryCarrier, Game().InGameDirectory().Timeout(60)) { ScenarioDiscovery(t.Database(),t.Resources(),0); }
S2_TEST(UpstreamScenarioDiscoveryItem, Game().InGameDirectory().Timeout(60)) { ScenarioDiscovery(t.Database(),t.Resources(),1); }
S2_TEST(UpstreamScenarioDiscoveryPerson, Game().InGameDirectory().Timeout(60)) { ScenarioDiscovery(t.Database(),t.Resources(),2); }
S2_TEST(UpstreamScenarioDiscoveryUnseen, Game().InGameDirectory().Timeout(60)) { ScenarioDiscovery(t.Database(),t.Resources(),3); }
S2_TEST(UpstreamScenarioDiscoveryLatched, Game().InGameDirectory().Timeout(60)) { ScenarioDiscovery(t.Database(),t.Resources(),4); }
S2_TEST(UpstreamScenarioDiscoveryScriptControl, Game().InGameDirectory().Timeout(60)) { ScenarioDiscovery(t.Database(),t.Resources(),5); }
S2_TEST(UpstreamScenarioInitialCarrier, Game().InGameDirectory().Timeout(60)) { ScenarioDiscovery(t.Database(),t.Resources(),6); }
S2_TEST(UpstreamScenarioInitialOtherTags, Game().InGameDirectory().Timeout(60)) { ScenarioDiscovery(t.Database(),t.Resources(),7); }
S2_TEST(UpstreamAICoverRangeAIFarElevated, Game().InGameDirectory().Timeout(60)) { AICoverRange(t.Database(),t.Resources(),0); }
S2_TEST(UpstreamAICoverRangeAINearElevated, Game().InGameDirectory().Timeout(60)) { AICoverRange(t.Database(),t.Resources(),1); }
S2_TEST(UpstreamAICoverRangeHumanFarElevated, Game().InGameDirectory().Timeout(60)) { AICoverRange(t.Database(),t.Resources(),2); }
S2_TEST(UpstreamAICoverRangeAIFarFlatBlocked, Game().InGameDirectory().Timeout(60)) { AICoverRange(t.Database(),t.Resources(),3); }
S2_TEST(UpstreamAICoverRangeHumanFarFlatBlocked, Game().InGameDirectory().Timeout(60)) { AICoverRange(t.Database(),t.Resources(),4); }
S2_TEST(UpstreamAICoverRangeAINearFlatBlocked, Game().InGameDirectory().Timeout(60)) { AICoverRange(t.Database(),t.Resources(),5); }
S2_TEST(UpstreamAICoverRangeHumanNearFlatBlocked, Game().InGameDirectory().Timeout(60)) { AICoverRange(t.Database(),t.Resources(),6); }
S2_TEST(UpstreamAICoverRangeHumanNearElevated, Game().InGameDirectory().Timeout(60)) { AICoverRange(t.Database(),t.Resources(),7); }
S2_TEST(UpstreamAICoverTargetIgnored, Game().InGameDirectory().Timeout(60)) { AICoverTargetReach(t.Database(),t.Resources(),7); }
S2_TEST(UpstreamAICoverTargetAIBeyond, Game().InGameDirectory().Timeout(60)) { AICoverTargetReach(t.Database(),t.Resources(),0); }
S2_TEST(UpstreamAICoverTargetHumanBeyond, Game().InGameDirectory().Timeout(60)) { AICoverTargetReach(t.Database(),t.Resources(),1); }
S2_TEST(UpstreamAICoverTargetAIReached, Game().InGameDirectory().Timeout(60)) { AICoverTargetReach(t.Database(),t.Resources(),2); }
S2_TEST(UpstreamAICoverTargetHumanReached, Game().InGameDirectory().Timeout(60)) { AICoverTargetReach(t.Database(),t.Resources(),3); }
S2_TEST(UpstreamAICoverTargetTile, Game().InGameDirectory().Timeout(60)) { AICoverTargetReach(t.Database(),t.Resources(),4); }
S2_TEST(UpstreamAICoverTargetPKBeyond, Game().InGameDirectory().Timeout(60)) { AICoverTargetReach(t.Database(),t.Resources(),5); }
S2_TEST(UpstreamAICoverTargetPKReached, Game().InGameDirectory().Timeout(60)) { AICoverTargetReach(t.Database(),t.Resources(),6); }
S2_TEST(UpstreamAICoverOriginStand, Game().InGameDirectory().Timeout(60)) { AICoverWeaponOrigin(t.Database(),t.Resources(),0); }
S2_TEST(UpstreamAICoverOriginCrouch, Game().InGameDirectory().Timeout(60)) { AICoverWeaponOrigin(t.Database(),t.Resources(),1); }
S2_TEST(UpstreamAICoverOriginCrawl, Game().InGameDirectory().Timeout(60)) { AICoverWeaponOrigin(t.Database(),t.Resources(),2); }
S2_TEST(UpstreamAICoverOriginTurn, Game().InGameDirectory().Timeout(60)) { AICoverWeaponOrigin(t.Database(),t.Resources(),3); }
S2_TEST(UpstreamAICoverOriginPosition, Game().InGameDirectory().Timeout(60)) { AICoverWeaponOrigin(t.Database(),t.Resources(),4); }
S2_TEST(UpstreamAICoverOriginNoWeaponArgument, Game().InGameDirectory().Timeout(60)) { AICoverWeaponOrigin(t.Database(),t.Resources(),5); }
S2_TEST(UpstreamAICoverOriginNoTarget, Game().InGameDirectory().Timeout(60)) { AICoverWeaponOrigin(t.Database(),t.Resources(),6); }
S2_TEST(UpstreamAICoverOriginHuman, Game().InGameDirectory().Timeout(60)) { AICoverWeaponOrigin(t.Database(),t.Resources(),7); }
S2_TEST(UpstreamAINearestContactAllyLive, Game().InGameDirectory().Timeout(60)) { AINearestContact(t.Database(),t.Resources(),0,0); }
S2_TEST(UpstreamAINearestContactAllyZeroHP, Game().InGameDirectory().Timeout(60)) { AINearestContact(t.Database(),t.Resources(),0,1); }
S2_TEST(UpstreamAINearestContactAllyNegativeHP, Game().InGameDirectory().Timeout(60)) { AINearestContact(t.Database(),t.Resources(),0,2); }
S2_TEST(UpstreamAINearestContactAllyTieZeroHP, Game().InGameDirectory().Timeout(60)) { AINearestContact(t.Database(),t.Resources(),0,3); }
S2_TEST(UpstreamAINearestContactAllyCorpse, Game().InGameDirectory().Timeout(60)) { AINearestContact(t.Database(),t.Resources(),0,4); }
S2_TEST(UpstreamAINearestContactAllyLivePosition, Game().InGameDirectory().Timeout(60)) { AINearestContact(t.Database(),t.Resources(),0,5); }
S2_TEST(UpstreamAINearestContactAllyKO, Game().InGameDirectory().Timeout(60)) { AINearestContact(t.Database(),t.Resources(),0,6); }
S2_TEST(UpstreamAINearestContactAllyTie, Game().InGameDirectory().Timeout(60)) { AINearestContact(t.Database(),t.Resources(),0,7); }
S2_TEST(UpstreamAINearestContactSuspectLive, Game().InGameDirectory().Timeout(60)) { AINearestContact(t.Database(),t.Resources(),1,0); }
S2_TEST(UpstreamAINearestContactSuspectZeroHP, Game().InGameDirectory().Timeout(60)) { AINearestContact(t.Database(),t.Resources(),1,1); }
S2_TEST(UpstreamAINearestContactSuspectNegativeHP, Game().InGameDirectory().Timeout(60)) { AINearestContact(t.Database(),t.Resources(),1,2); }
S2_TEST(UpstreamAINearestContactSuspectTieZeroHP, Game().InGameDirectory().Timeout(60)) { AINearestContact(t.Database(),t.Resources(),1,3); }
S2_TEST(UpstreamAINearestContactSuspectCorpse, Game().InGameDirectory().Timeout(60)) { AINearestContact(t.Database(),t.Resources(),1,4); }
S2_TEST(UpstreamAINearestContactSuspectLivePosition, Game().InGameDirectory().Timeout(60)) { AINearestContact(t.Database(),t.Resources(),1,5); }
S2_TEST(UpstreamAINearestContactSuspectKO, Game().InGameDirectory().Timeout(60)) { AINearestContact(t.Database(),t.Resources(),1,6); }
S2_TEST(UpstreamAINearestContactSuspectTie, Game().InGameDirectory().Timeout(60)) { AINearestContact(t.Database(),t.Resources(),1,7); }
S2_TEST(UpstreamAINearestContactSharedLive, Game().InGameDirectory().Timeout(60)) { AINearestContact(t.Database(),t.Resources(),2,0); }
S2_TEST(UpstreamAINearestContactSharedZeroHP, Game().InGameDirectory().Timeout(60)) { AINearestContact(t.Database(),t.Resources(),2,1); }
S2_TEST(UpstreamAINearestContactSharedCorpse, Game().InGameDirectory().Timeout(60)) { AINearestContact(t.Database(),t.Resources(),2,4); }
S2_TEST(UpstreamAINearestContactSharedTie, Game().InGameDirectory().Timeout(60)) { AINearestContact(t.Database(),t.Resources(),2,7); }
S2_TEST(UpstreamAITacticalViewsCached, Game().InGameDirectory().Timeout(60)) { AITacticalWorldViews(t.Database(),t.Resources(),0); }
S2_TEST(UpstreamAITacticalViewsNeutral, Game().InGameDirectory().Timeout(60)) { AITacticalWorldViews(t.Database(),t.Resources(),1); }
S2_TEST(UpstreamAITacticalViewsAllied, Game().InGameDirectory().Timeout(60)) { AITacticalWorldViews(t.Database(),t.Resources(),2); }
S2_TEST(UpstreamAITacticalViewsHuman, Game().InGameDirectory().Timeout(60)) { AITacticalWorldViews(t.Database(),t.Resources(),3); }
S2_TEST(UpstreamAITacticalViewsTransition, Game().InGameDirectory().Timeout(60)) { AITacticalWorldViews(t.Database(),t.Resources(),4); }
S2_TEST(UpstreamAITacticalViewsSavedPlayer, Game().InGameDirectory().Timeout(60)) { AITacticalWorldViews(t.Database(),t.Resources(),5); }
S2_TEST(UpstreamAITacticalViewsNoSavedPlayer, Game().InGameDirectory().Timeout(60)) { AITacticalWorldViews(t.Database(),t.Resources(),6); }
S2_TEST(UpstreamAITacticalViewsNoCommander, Game().InGameDirectory().Timeout(60)) { AITacticalWorldViews(t.Database(),t.Resources(),7); }
S2_TEST(UpstreamAITacticalViewsNoWorld, Game().InGameDirectory().Timeout(60)) { AITacticalWorldViews(t.Database(),t.Resources(),8); }
S2_TEST(UpstreamAITacticalViewsOwnKO, Game().InGameDirectory().Timeout(60)) { AITacticalWorldViews(t.Database(),t.Resources(),9); }
S2_TEST(UpstreamAITacticalViewsForeignBackref, Game().InGameDirectory().Timeout(60)) { AITacticalWorldViews(t.Database(),t.Resources(),10); }
S2_TEST(UpstreamAITacticalViewsReowned, Game().InGameDirectory().Timeout(60)) { AITacticalWorldViews(t.Database(),t.Resources(),11); }
S2_TEST(UpstreamAITacticalViewsNoFighters, Game().InGameDirectory().Timeout(60)) { AITacticalWorldViews(t.Database(),t.Resources(),12); }
S2_TEST(UpstreamOwnedAICommanderRosters, Game().InGameDirectory().Timeout(60)) { OwnedAICommanderRosters(t.Database(), t.Resources()); }
S2_TEST(UpstreamNavigationColouringOccupancy) { NavigationColouringOccupancy(); }
S2_TEST(UpstreamMissingNavigationColourer) { NavigationColouringOccupancy(1); }
S2_TEST(UpstreamStaleNavigationColourer) { NavigationColouringOccupancy(2); }
S2_TEST(UpstreamRagdollRestoration) { RagdollRestoration(); }
S2_TEST(UpstreamFogSurfaceEligibility) { FogSurfaceEligibility(); }
S2_TEST(UpstreamHeadRenderTopology, Game().InGameDirectory()) { HeadRenderTopology(t.Database(),t.Resources()); }
S2_TEST(UpstreamNegativeMeshBounds) { NegativeMeshBounds(); }
S2_TEST(UpstreamSniperTargetlessProbe, Game().InGameDirectory().Timeout(60)) { SniperHeldAim(t.Database(), t.Resources(), true); }
S2_TEST(UpstreamSniperHeldAim, Game().InGameDirectory().Timeout(60)) { SniperHeldAim(t.Database(), t.Resources()); }
S2_TEST(UpstreamSnipeTileRestriction, Game()) { SnipeTileRestriction(t.Database(),t.Resources()); }
S2_TEST(UpstreamPersonClueCreation, Game().InGameDirectory().Timeout(60)) { PersonClueCreation(t.Database(), t.Resources()); }
S2_TEST_CASES(NativeCriticalResistancePerk, 0, 7, Game().InGameDirectory().Label("extended").Timeout(120))
{
    NativeCriticalResistancePerk(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeCriticalPKResistance, 0, 5, Game().InGameDirectory().Label("extended").Timeout(120))
{
    NativeCriticalPKResistance(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeCriticalSeverityPerk, 0, 7, Game().InGameDirectory().Label("extended").Timeout(120))
{
    NativeCriticalSeverityPerk(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeCriticalDifficultyFallback, 0, 10, Game().InGameDirectory().Label("extended").Timeout(120))
{
    NativeCriticalDifficultyFallback(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeMeleeCalledShot, 0, 14, Game().InGameDirectory().Label("extended").Timeout(120))
{
    NativeMeleeCalledShot(t.Database(),t.Resources(),t.Case());
}
S2_TEST(UpstreamMeleeImpactCurrentTarget, Game()) { NativeMeleeCalledShot(t.Database(), t.Resources(), 0, 1); }
S2_TEST(UpstreamMeleeImpactStationaryTarget, Game()) { NativeMeleeCalledShot(t.Database(), t.Resources(), 0, 0); }
S2_TEST_CASES(NativeRangedCalledShot, 0, 5, Game().InGameDirectory().Label("extended").Timeout(120))
{
    NativeRangedCalledShot(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeToHitAwareness, 0, 14, Game().InGameDirectory().Label("extended").Timeout(120))
{
    NativeToHitAwareness(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeToHitNight, 0, 11, Game().InGameDirectory().Label("extended").Timeout(120))
{
    NativeToHitNight(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeKnifeWorldContext, 0, 3, Game().InGameDirectory().Label("extended").Timeout(120))
{
    NativeKnifeWorldContext(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeKnifeImpactDirection, 0, 3, Game().InGameDirectory().Label("extended").Timeout(120))
{
    NativeKnifeImpactDirection(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeKnifeLaunchTarget, 0, 4, Game().InGameDirectory().Label("extended").Timeout(120))
{
    NativeKnifeLaunchTarget(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeKnifeCalledShot, 0, 5, Game().InGameDirectory().Label("extended").Timeout(120))
{
    NativeKnifeCalledShot(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeKnifeChanceTruncation, 0, 5, Game().InGameDirectory().Label("extended").Timeout(120))
{
    NativeKnifeChanceTruncation(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeKnifeBallisticRange, 0, 9, Game().InGameDirectory().Label("extended").Timeout(120))
{
    NativeKnifeBallisticRange(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeKnifeAccuracyRange, 0, 5, Game().InGameDirectory().Label("extended").Timeout(120))
{
    NativeKnifeAccuracyRange(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeKnifeLaunchSpeed, 0, 7, Game().InGameDirectory().Label("extended").Timeout(120))
{
    NativeKnifeLaunchSpeed(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeKnifeFractionalRange, 0, 5, Game().InGameDirectory().Label("extended").Timeout(120))
{
    NativeKnifeFractionalRange(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeKnifeSkillContext, 0, 5, Game().InGameDirectory().Label("extended").Timeout(120))
{
    NativeKnifeSkillContext(t.Database(),t.Resources(),t.Case());
}
S2_TEST(NativeDBOverlaySentinel0, Database().InGameDirectory().Label("extended").Timeout(120)) { NativeDBOverlaySentinel(t.Database(),0); }
S2_TEST(NativeDBOverlaySentinel1, Database().InGameDirectory().Label("extended").Timeout(120)) { NativeDBOverlaySentinel(t.Database(),1); }
S2_TEST(NativeDBOverlaySentinel2, Database().InGameDirectory().Label("extended").Timeout(120)) { NativeDBOverlaySentinel(t.Database(),2); }
S2_TEST(NativeDBOverlaySentinel3, Database().InGameDirectory().Label("extended").Timeout(120)) { NativeDBOverlaySentinel(t.Database(),3); }
S2_TEST(NativeDBOverlaySentinel4, Database().InGameDirectory().Label("extended").Timeout(120)) { NativeDBOverlaySentinel(t.Database(),4); }
S2_TEST(NativeDBOverlaySentinel5, Database().InGameDirectory().Label("extended").Timeout(120)) { NativeDBOverlaySentinel(t.Database(),5); }
S2_TEST(NativeDBOverlaySentinel6, Database().InGameDirectory().Label("extended").Timeout(120)) { NativeDBOverlaySentinel(t.Database(),6); }
S2_TEST(NativeDBOverlaySentinel7, Database().InGameDirectory().Label("extended").Timeout(120)) { NativeDBOverlaySentinel(t.Database(),7); }
S2_TEST(NativeDBOverlaySentinel8, Database().InGameDirectory().Label("extended").Timeout(120)) { NativeDBOverlaySentinel(t.Database(),8); }
S2_TEST(NativeDBOverlaySentinel9, Database().InGameDirectory().Label("extended").Timeout(120)) { NativeDBOverlaySentinel(t.Database(),9); }
S2_TEST(NativeDifficultyCanSaveOverlay0, Database().InGameDirectory().Label("extended").Timeout(120)) { NativeDBOverlaySentinel(t.Database(),10); }
S2_TEST(NativeDifficultyCanSaveOverlay1, Database().InGameDirectory().Label("extended").Timeout(120)) { NativeDBOverlaySentinel(t.Database(),11); }
S2_TEST(NativeDifficultyCanSaveOverlay2, Database().InGameDirectory().Label("extended").Timeout(120)) { NativeDBOverlaySentinel(t.Database(),12); }
S2_TEST_CASES(NativeCriticalProbabilityPrecision, 0, 8, Game().InGameDirectory().Label("extended").Timeout(120))
{
    NativeCriticalProbabilityPrecision(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeCriticalForced, 0, 7, Game().InGameDirectory().Label("extended").Timeout(120))
{
    NativeCriticalForced(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeCriticalCapOrder, 0, 7, Game().InGameDirectory().Label("extended").Timeout(120))
{
    NativeCriticalCapOrder(t.Database(),t.Resources(),t.Case());
}
S2_TEST(NativeCriticalDamageFactor0, Game().InGameDirectory().Label("extended").Timeout(120))
{
    NativeCriticalDamageFactor(t.Database(),t.Resources(),0);
}
S2_TEST(NativeCriticalDamageFactor1, Game().InGameDirectory().Label("extended").Timeout(120))
{
    NativeCriticalDamageFactor(t.Database(),t.Resources(),1);
}
S2_TEST(NativeCriticalDamageFactor2, Game().InGameDirectory().Label("extended").Timeout(120))
{
    NativeCriticalDamageFactor(t.Database(),t.Resources(),2);
}
S2_TEST(NativeCriticalDamageFactor3, Game().InGameDirectory().Label("extended").Timeout(120))
{
    NativeCriticalDamageFactor(t.Database(),t.Resources(),3);
}
S2_TEST(NativeCriticalDamageFactor4, Game().InGameDirectory().Label("extended").Timeout(120))
{
    NativeCriticalDamageFactor(t.Database(),t.Resources(),4);
}
S2_TEST(NativeCriticalDamageFactor5, Game().InGameDirectory().Label("extended").Timeout(120))
{
    NativeCriticalDamageFactor(t.Database(),t.Resources(),5);
}
S2_TEST(NativeCriticalDamageFactor6, Game().InGameDirectory().Label("extended").Timeout(120))
{
    NativeCriticalDamageFactor(t.Database(),t.Resources(),6);
}
S2_TEST(NativeCriticalDamageFactor7, Game().InGameDirectory().Label("extended").Timeout(120))
{
    NativeCriticalDamageFactor(t.Database(),t.Resources(),7);
}
S2_TEST(NativeCriticalDamageFactor8, Game().InGameDirectory().Label("extended").Timeout(120))
{
    NativeCriticalDamageFactor(t.Database(),t.Resources(),8);
}
S2_TEST(NativeCriticalDamageFactor9, Game().InGameDirectory().Label("extended").Timeout(120))
{
    NativeCriticalDamageFactor(t.Database(),t.Resources(),9);
}
S2_TEST(NativeCriticalSeverityApply0, Game().InGameDirectory().Label("extended").Timeout(120))
{
    NativeCriticalDamageFactor(t.Database(),t.Resources(),10);
}
S2_TEST(NativeCriticalSeverityApply1, Game().InGameDirectory().Label("extended").Timeout(120))
{
    NativeCriticalDamageFactor(t.Database(),t.Resources(),11);
}
S2_TEST(NativeCriticalSeverityApply2, Game().InGameDirectory().Label("extended").Timeout(120))
{
    NativeCriticalDamageFactor(t.Database(),t.Resources(),12);
}
S2_TEST(NativeCriticalSeverityApply3, Game().InGameDirectory().Label("extended").Timeout(120))
{
    NativeCriticalDamageFactor(t.Database(),t.Resources(),13);
}
S2_TEST(NativeCriticalSeverityApply4, Game().InGameDirectory().Label("extended").Timeout(120))
{
    NativeCriticalDamageFactor(t.Database(),t.Resources(),14);
}
S2_TEST(NativeCriticalSeverityApply5, Game().InGameDirectory().Label("extended").Timeout(120))
{
    NativeCriticalDamageFactor(t.Database(),t.Resources(),15);
}
S2_TEST(NativeCriticalSeverityApply6, Game().InGameDirectory().Label("extended").Timeout(120))
{
    NativeCriticalDamageFactor(t.Database(),t.Resources(),16);
}
S2_TEST(NativeCriticalSeverityApply7, Game().InGameDirectory().Label("extended").Timeout(120))
{
    NativeCriticalDamageFactor(t.Database(),t.Resources(),17);
}
S2_TEST_CASES(NativeCriticalSeverityDraw, 0, 5, Game().InGameDirectory().Label("extended").Timeout(120))
{
    NativeCriticalSeverityDraw(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeBackstabAwareness, 0, 9, Game().InGameDirectory().Label("extended").Timeout(120))
{
    NativeBackstabAwareness(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeMeleeKnifeCritical, 0, 7, Game().InGameDirectory().Label("extended").Timeout(120))
{
    NativeMeleeKnifeCritical(t.Database(),t.Resources(),t.Case());
}
S2_TEST(UpstreamEquippedMeleeAttackCursor, Game()) { EquippedMeleeAttackCursor(t.Database(),t.Resources()); }
S2_TEST(UpstreamMeleeAttackCursor, Game().InGameDirectory().Timeout(60)) { MeleeAttackCursor(t.Database()); }
S2_TEST(UpstreamBlockedAttackCaption, Game().InGameDirectory().Timeout(60)) { AttackCaptionWithoutHitChance(t.Database(), false); }
S2_TEST(UpstreamReloadAttackCaption, Game().InGameDirectory().Timeout(60)) { AttackCaptionWithoutHitChance(t.Database(), true); }
S2_TEST(UpstreamExactAttackPreviewTarget, Game().InGameDirectory().Timeout(60)) { ExactAttackPreviewTarget(t.Database(), t.Resources()); }
S2_TEST(UpstreamEqualGroupAttackCaption, Game().InGameDirectory().Timeout(60)) { GroupAttackPreview(t.Database(), t.Resources(), false); }
S2_TEST(UpstreamMixedGroupAttackCaption, Game().InGameDirectory().Timeout(60)) { GroupAttackPreview(t.Database(), t.Resources(), true); }
S2_TEST(UpstreamMissingAttackTargetCaption, Game().InGameDirectory().Timeout(60)) { AttackCaptionWithoutHitChance(t.Database(), false, true); }
S2_TEST(UpstreamPKDamageResistanceGate, Database().InGameDirectory().Timeout(60)) { PKDamageRouting(t.Database(),12); }
S2_TEST(UpstreamPKDamagePenetratingCritical, Database().InGameDirectory().Timeout(60)) { PKDamageRouting(t.Database(),13); }
S2_TEST(UpstreamPKWorldStopped, Game().InGameDirectory().Timeout(60)) { PKWorldDamageRouting(t.Database(),t.Resources(),0); }
S2_TEST(UpstreamPKWorldBypass, Game().InGameDirectory().Timeout(60)) { PKWorldDamageRouting(t.Database(),t.Resources(),1); }
S2_TEST(UpstreamPKWorldRejected, Game().InGameDirectory().Timeout(60)) { PKWorldDamageRouting(t.Database(),t.Resources(),2); }
S2_TEST(UpstreamPKWorldPenetrating, Game().InGameDirectory().Timeout(60)) { PKWorldDamageRouting(t.Database(),t.Resources(),3); }
S2_TEST(UpstreamPKWorldZero, Game().InGameDirectory().Timeout(60)) { PKWorldDamageRouting(t.Database(),t.Resources(),4); }
S2_TEST(UpstreamPKDamageStopped, Database().InGameDirectory().Timeout(60)) { PKDamageRouting(t.Database(),0); }
S2_TEST(UpstreamPKDamagePenetrating, Database().InGameDirectory().Timeout(60)) { PKDamageRouting(t.Database(),1); }
S2_TEST(UpstreamPKDamageBypass, Database().InGameDirectory().Timeout(60)) { PKDamageRouting(t.Database(),2); }
S2_TEST(UpstreamPKDamageCritical, Database().InGameDirectory().Timeout(60)) { PKDamageRouting(t.Database(),3); }
S2_TEST(UpstreamPKDamageZero, Database().InGameDirectory().Timeout(60)) { PKDamageRouting(t.Database(),4); }
S2_TEST(UpstreamPKDamageOverkill, Database().InGameDirectory().Timeout(60)) { PKDamageRouting(t.Database(),5); }
S2_TEST(UpstreamPKDamageGodMode, Database().InGameDirectory().Timeout(60)) { PKDamageRouting(t.Database(),6); }
S2_TEST(UpstreamPKDamageBroken, Database().InGameDirectory().Timeout(60)) { PKDamageRouting(t.Database(),7); }
S2_TEST(UpstreamPKDamageEmpty, Database().InGameDirectory().Timeout(60)) { PKDamageRouting(t.Database(),8); }
S2_TEST(UpstreamPKDamageRejected, Database().InGameDirectory().Timeout(60)) { PKDamageRouting(t.Database(),9); }
S2_TEST(UpstreamPKDamageHuman, Database().InGameDirectory().Timeout(60)) { PKDamageRouting(t.Database(),10); }
S2_TEST(UpstreamPKDamageHumanGodMode, Database().InGameDirectory().Timeout(60)) { PKDamageRouting(t.Database(),11); }
S2_TEST(UpstreamNoManufacturedBleedingBlocked, Game().InGameDirectory().Timeout(60)) { NoManufacturedBleeding(t.Database(),t.Resources(),true); }
S2_TEST(UpstreamNoManufacturedBleedingHit, Game().InGameDirectory().Timeout(60)) { NoManufacturedBleeding(t.Database(),t.Resources(),false); }
S2_TEST(UpstreamBleedingReadout, Game().InGameDirectory().Timeout(60)) { BleedingReadout(t.Database(),t.Resources()); }
S2_TEST_CASES(NativeDirectAttackXP, 0, 18, Game().InGameDirectory().Label("extended").Timeout(120))
{
    NativeDirectAttackXP(t.Database(),t.Resources(),t.Case());
}
S2_TEST_CASES(NativeFatalBleedingXP, 0, 10, Game().InGameDirectory().Label("extended").Timeout(120))
{
    NativeFatalBleedingXP(t.Database(),t.Resources(),t.Case());
}
S2_TEST(UpstreamPeriodicBleedFractional, Game().InGameDirectory().Timeout(60)) { PeriodicBleedingPipeline(t.Database(),t.Resources(),0); }
S2_TEST(UpstreamPeriodicBleedWhole, Game().InGameDirectory().Timeout(60)) { PeriodicBleedingPipeline(t.Database(),t.Resources(),1); }
S2_TEST(UpstreamPeriodicBleedLowNine, Game().InGameDirectory().Timeout(60)) { PeriodicBleedingPipeline(t.Database(),t.Resources(),2); }
S2_TEST(UpstreamPeriodicBleedLowTen, Game().InGameDirectory().Timeout(60)) { PeriodicBleedingPipeline(t.Database(),t.Resources(),3); }
S2_TEST(UpstreamPeriodicBleedTruncation, Game().InGameDirectory().Timeout(60)) { PeriodicBleedingPipeline(t.Database(),t.Resources(),4); }
S2_TEST(UpstreamPeriodicBleedStopped, Game().InGameDirectory().Timeout(60)) { PeriodicBleedingPipeline(t.Database(),t.Resources(),5); }
S2_TEST(UpstreamPeriodicBleedOldEvent, Game().InGameDirectory().Timeout(60)) { PeriodicBleedingPipeline(t.Database(),t.Resources(),6); }
S2_TEST(UpstreamPeriodicBleedReplica, Game().InGameDirectory().Timeout(60)) { PeriodicBleedingPipeline(t.Database(),t.Resources(),7); }
S2_TEST(UpstreamPeriodicBleedRealtime, Game().InGameDirectory().Timeout(60)) { PeriodicBleedingPipeline(t.Database(),t.Resources(),8); }
S2_TEST(UpstreamPeriodicBleedClue, Game().InGameDirectory().Timeout(60)) { PeriodicBleedingPipeline(t.Database(),t.Resources(),9); }
S2_TEST(UpstreamPeriodicBleedUnconscious, Game().InGameDirectory().Timeout(60)) { PeriodicBleedingPipeline(t.Database(),t.Resources(),10); }
S2_TEST(UpstreamRayFirstTurnZero, Game().InGameDirectory().Timeout(60)) { RayShooterFirstTurn(t.Database(),t.Resources(),0); }
S2_TEST(UpstreamRayFirstTurnOne, Game().InGameDirectory().Timeout(60)) { RayShooterFirstTurn(t.Database(),t.Resources(),1); }
S2_TEST(UpstreamRayFirstTurnLater, Game().InGameDirectory().Timeout(60)) { RayShooterFirstTurn(t.Database(),t.Resources(),2); }
S2_TEST(UpstreamRayFirstTurnNoShooter, Game().InGameDirectory().Timeout(60)) { RayShooterFirstTurn(t.Database(),t.Resources(),3); }
S2_TEST(UpstreamCriticalLifetimeRefresh, Game().InGameDirectory().Timeout(60)) { PeriodicCriticalLifetime(t.Database(),t.Resources(),0); }
S2_TEST(UpstreamCriticalLifetimeFinish, Game().InGameDirectory().Timeout(60)) { PeriodicCriticalLifetime(t.Database(),t.Resources(),1); }
S2_TEST(UpstreamCriticalLifetimeRealtime, Game().InGameDirectory().Timeout(60)) { PeriodicCriticalLifetime(t.Database(),t.Resources(),2); }
S2_TEST(UpstreamCriticalLifetimePermanent, Game().InGameDirectory().Timeout(60)) { PeriodicCriticalLifetime(t.Database(),t.Resources(),3); }
S2_TEST(UpstreamCriticalLifetimeSuspended, Game().InGameDirectory().Timeout(60)) { PeriodicCriticalLifetime(t.Database(),t.Resources(),4); }
S2_TEST(UpstreamPeriodicClockThresholds, Game().InGameDirectory().Timeout(60)) { PeriodicUnitClocks(t.Database(),t.Resources(),false); }
S2_TEST(UpstreamPeriodicClockIndependence, Game().InGameDirectory().Timeout(60)) { PeriodicUnitClocks(t.Database(),t.Resources(),true); }
S2_TEST(UpstreamFractionalBleedingNoHit, Game().InGameDirectory().Timeout(60)) { PeriodicBleedingAttack(t.Database(),t.Resources(),true); }
S2_TEST(UpstreamIntegerBleedingHit, Game().InGameDirectory().Timeout(60)) { PeriodicBleedingAttack(t.Database(),t.Resources(),false); }
S2_TEST(UpstreamLooseRayRicochet, Game().InGameDirectory().Timeout(60)) { LooseRayRicochet(t.Database(),t.Resources(),0); }
S2_TEST(UpstreamLooseRayProbabilityZero, Game().InGameDirectory().Timeout(60)) { LooseRayRicochet(t.Database(),t.Resources(),1); }
S2_TEST(UpstreamLooseRayNormalIncidence, Game().InGameDirectory().Timeout(60)) { LooseRayRicochet(t.Database(),t.Resources(),2); }
S2_TEST(UpstreamLooseRayProbabilityEquality, Game().InGameDirectory().Timeout(60)) { LooseRayRicochet(t.Database(),t.Resources(),3); }
S2_TEST(UpstreamLooseRayReflectedClear, Game().InGameDirectory().Timeout(60)) { LooseRayRicochet(t.Database(),t.Resources(),4); }
S2_TEST(UpstreamLooseRayStop, Game().InGameDirectory().Timeout(60)) { LooseRayTermination(t.Database(),t.Resources(),true); }
S2_TEST(UpstreamLooseRayTerminalEnergy, Game().InGameDirectory().Timeout(60)) { LooseRayTermination(t.Database(),t.Resources(),false); }
S2_TEST(UpstreamLooseRayIncidentalFragment, Game().InGameDirectory().Timeout(60)) { LooseRayIncidental(t.Database(),t.Resources(),0); }
S2_TEST(UpstreamLooseRayIncidentalCertain, Game().InGameDirectory().Timeout(60)) { LooseRayIncidental(t.Database(),t.Resources(),1); }
S2_TEST(UpstreamLooseRayIncidentalZeroMiss, Game().InGameDirectory().Timeout(60)) { LooseRayIncidental(t.Database(),t.Resources(),2); }
S2_TEST(UpstreamLooseRayIncidentalZeroEquality, Game().InGameDirectory().Timeout(60)) { LooseRayIncidental(t.Database(),t.Resources(),3); }
S2_TEST(UpstreamLooseRayIncidentalThresholdEquality, Game().InGameDirectory().Timeout(60)) { LooseRayIncidental(t.Database(),t.Resources(),4); }
S2_TEST(UpstreamLooseRayIncidentalThresholdMiss, Game().InGameDirectory().Timeout(60)) { LooseRayIncidental(t.Database(),t.Resources(),5); }
S2_TEST(UpstreamLooseRayIncidentalIntended, Game().InGameDirectory().Timeout(60)) { LooseRayIncidental(t.Database(),t.Resources(),6); }
S2_TEST(UpstreamLooseRayIncidentalIgnored, Game().InGameDirectory().Timeout(60)) { LooseRayIncidental(t.Database(),t.Resources(),7); }
S2_TEST(UpstreamLooseRayIncidentalRepeated, Game().InGameDirectory().Timeout(60)) { LooseRayIncidental(t.Database(),t.Resources(),8); }
S2_TEST(UpstreamLooseRayIncidentalReflected, Game().InGameDirectory().Timeout(60)) { LooseRayIncidental(t.Database(),t.Resources(),9); }
S2_TEST(UpstreamLooseRayIncidentalObstacle, Game().InGameDirectory().Timeout(60)) { LooseRayIncidental(t.Database(),t.Resources(),10); }
S2_TEST(UpstreamLooseRayIncidentalIntendedObstacle, Game().InGameDirectory().Timeout(60)) { LooseRayIncidental(t.Database(),t.Resources(),11); }
S2_TEST(UpstreamLooseRayIncidentalWorldDamage, Game().InGameDirectory().Timeout(60)) { LooseRayIncidental(t.Database(),t.Resources(),12); }
S2_TEST(UpstreamLooseRayIncidentalDay, Game().InGameDirectory().Timeout(60)) { LooseRayIncidental(t.Database(),t.Resources(),13); }
S2_TEST(UpstreamLooseRayIncidentalNight, Game().InGameDirectory().Timeout(60)) { LooseRayIncidental(t.Database(),t.Resources(),14); }
S2_TEST(UpstreamLooseRayBounds, Game().InGameDirectory().Timeout(60)) { LooseRayBounds(t.Database(),t.Resources()); }
S2_TEST(UpstreamRestoreActionState, Game().InGameDirectory().Timeout(60)) { RestoreActionState(t.Database(), t.Resources(), false); }
S2_TEST(UpstreamZoneReentryActionState, Game().InGameDirectory().Timeout(60)) { RestoreActionState(t.Database(), t.Resources(), true); }
S2_TEST(UpstreamRestoreBuildingHulls, Game().InGameDirectory().Timeout(60)) { RestoreBuildingHulls(t.Database(), t.Resources()); }
S2_TEST(UpstreamCarriedCorpseStability, Game().InGameDirectory().Timeout(60)) { CarriedCorpseStability(t.Database(), t.Resources()); }
S2_TEST(UpstreamReplacementPersonInventoryClue, Game().InGameDirectory().Timeout(60)) { PersonClueCreation(t.Database(), t.Resources(), true); }
S2_TEST(UpstreamInventoryNoPlaceBackpack, Game()) { InventoryNoPlaceUI(t.Database(),t.Resources(),0); }
S2_TEST(UpstreamInventoryNoPlaceAnyPlace, Game()) { InventoryNoPlaceUI(t.Database(),t.Resources(),1); }
S2_TEST(UpstreamInventoryNoPlaceRoomControl, Game()) { InventoryNoPlaceUI(t.Database(),t.Resources(),2); }
S2_TEST(UpstreamInventoryNoPlaceFreedControl, Game()) { InventoryNoPlaceUI(t.Database(),t.Resources(),3); }
S2_TEST(UpstreamInventoryNoPlaceEquipDenied, Game()) { InventoryNoPlaceUI(t.Database(),t.Resources(),4); }
S2_TEST(UpstreamInventoryNoPlaceMissingHand, Game()) { InventoryNoPlaceUI(t.Database(),t.Resources(),5); }
S2_TEST(UpstreamCorpseSnapFailure, Game().InGameDirectory().Timeout(60)) { FailedCorpseSnap(t.Database(), t.Resources()); }
S2_TEST(UpstreamMovementCriticalProbe, Game().InGameDirectory().Timeout(60)) { MovementCriticalProbe(t.Database(), t.Resources()); }
S2_TEST(UpstreamLatestRouteCommand, Game().InGameDirectory().Timeout(60)) { LatestRouteCommand(t.Database(), t.Resources()); }
S2_TEST(UpstreamOversizedDialogueLine, Game().InGameDirectory().Timeout(60)) { OversizedDialogueLine(t.Database(), t.Resources()); }
S2_TEST(UpstreamMarkupDialogueProgress, Game().InGameDirectory().Timeout(60)) { OversizedDialogueLine(t.Database(), t.Resources(), true); }
S2_TEST(UpstreamMarkupLeadingWhitespace, Game().InGameDirectory().Timeout(60)) { MarkupLeadingWhitespace(t.Database(),t.Resources()); }
S2_TEST(ConvenienceMarkupSymbols, Game()) { MarkupConvenienceSymbols(t.Database(),t.Resources()); }
S2_TEST(UpstreamDialogueFormattedPagination, Game().InGameDirectory().DummyVideo().Timeout(60))
{
    OversizedDialogueLine(t.Database(), t.Resources(), 3, 1);
}
S2_TEST(UpstreamDialogueFormattedPagination150, Game().InGameDirectory().DummyVideo().Timeout(60))
{
    OversizedDialogueLine(t.Database(), t.Resources(), 3, 1.5f);
}
S2_TEST(UpstreamDialogueFormattedPagination200, Game().InGameDirectory().DummyVideo().Timeout(60))
{
    OversizedDialogueLine(t.Database(), t.Resources(), 3, 2.0f);
}
S2_TEST(UpstreamDialogueNormalPagination, Game().InGameDirectory().Timeout(60)) { OversizedDialogueLine(t.Database(), t.Resources(), 2); }
S2_TEST(UpstreamForcedMoveItemEligibility, Game().InGameDirectory().Timeout(60)) { ForcedMoveItemEligibility(t.Database(),t.Resources()); }
S2_TEST(UpstreamInterruptedMovementRouteSave, Game()) { InterruptedMovementRoute(t.Database(),t.Resources(),true); }
S2_TEST(UpstreamInterruptedMovementRoute, Game()) { InterruptedMovementRoute(t.Database(),t.Resources()); }
S2_TEST(UpstreamMovementFullCancelAction, Game()) { MovementFullCancelAction(t.Database(),t.Resources()); }
S2_TEST(UpstreamMovementFirstStepCancel, Game().InGameDirectory().Timeout(60)) { MovementCallbackCancellation(t.Database(), t.Resources(), 1); }
S2_TEST(UpstreamMovementNextStepCancel, Game().InGameDirectory().Timeout(60)) { MovementCallbackCancellation(t.Database(), t.Resources(), 2); }
S2_TEST(UpstreamMovementFirstStepRelease, Game().InGameDirectory().Timeout(60))
{
    MovementCallbackCancellation(t.Database(), t.Resources(), 1, true);
}
S2_TEST(UpstreamMovementNextStepRelease, Game().InGameDirectory().Timeout(60))
{
    MovementCallbackCancellation(t.Database(), t.Resources(), 2, true);
}
S2_TEST(UpstreamHideCooldown, Game().InGameDirectory().Timeout(60)) { HideCooldown(t.Database(), t.Resources()); }
S2_TEST(UpstreamExplicitHideState, Game()) { ExplicitHideState(t.Database(), t.Resources()); }
S2_TEST(UpstreamGroupHideShortcut, Game()) { GroupHideShortcut(t.Database(), t.Resources()); }
S2_TEST(UpstreamScriptHideState, Game()) { ScriptHideState(t.Database(), t.Resources()); }
S2_TEST(UpstreamThrownKnifeOrientation, Game()) { ThrownKnifeOrientation(t.Database(), t.Resources()); }
S2_TEST(UpstreamMixedHideButton, Game().InGameDirectory().Timeout(60)) { MixedActionButton(t.Database(), t.Resources(), true); }
S2_TEST(UpstreamMixedStrafeButton, Game().InGameDirectory().Timeout(60)) { MixedActionButton(t.Database(), t.Resources(), false); }
S2_TEST(UpstreamMountedModeButton, Game().InGameDirectory().Timeout(60)) { EffectiveWeaponMode(t.Database(), t.Resources(), 3); }
S2_TEST(UpstreamMountedWeaponSubmenu, Game().InGameDirectory().Timeout(60)) { EffectiveWeaponMode(t.Database(), t.Resources(), 2); }
S2_TEST(UpstreamMountedWeaponModeUI, Game().InGameDirectory().Timeout(60)) { EffectiveWeaponMode(t.Database(), t.Resources(), true); }
S2_TEST(UpstreamEffectiveWeaponMode, Game().InGameDirectory().Timeout(60)) { EffectiveWeaponMode(t.Database(), t.Resources()); }
S2_TEST(UpstreamRenderRemoval) { RenderRemoval(); }
S2_TEST(UpstreamRenderPassCompaction) { RenderPassCompaction(); }
S2_TEST(UpstreamStateLifetime) { ReentrantStateLifetime(); }
S2_TEST(UpstreamMountedModeCommand) { MountedModeCommand(); }
S2_TEST(UpstreamInvalidAIWeapon) { InvalidAIWeapon(); }
S2_TEST(UpstreamStaleCannonSelection) { StaleWeaponReferences(0); }
S2_TEST(UpstreamStaleFirearmType) { StaleWeaponReferences(1); }
S2_TEST(UpstreamStaleMeleeType) { StaleWeaponReferences(2); }
S2_TEST(UpstreamStaleAIReaction) { StaleAIReaction(); }
S2_TEST(UpstreamOverlappingUnitLocks) { OverlappingUnitLocks(); }
S2_TEST(UpstreamInvalidUnitLocks) { InvalidUnitLocks(); }
S2_TEST(UpstreamDeadUnitLocksSingle, Game().InGameDirectory().Timeout(60)) { DeadUnitLocks(t.Database(), t.Resources(), 0); }
S2_TEST(UpstreamDeadUnitLocksMoving, Game().InGameDirectory().Timeout(60)) { DeadUnitLocks(t.Database(), t.Resources(), 1); }
S2_TEST(UpstreamDeadUnitLocksSelection, Game().InGameDirectory().Timeout(60)) { DeadUnitLocks(t.Database(), t.Resources(), 2); }
S2_TEST(UpstreamQueueLifetime) { ReentrantQueueLifetime(false); }
S2_TEST(UpstreamQueueAnimationLifetime) { ReentrantQueueLifetime(true); }
S2_TEST(UpstreamPKLeave) { ScriptPK(true); }
S2_TEST(UpstreamPKWear) { ScriptPK(false); }
S2_TEST(UpstreamPKEquipment) { PKEquipmentTransfer(); }
S2_TEST(UpstreamPKFixedWeapon) { PKFixedWeaponPolicy(); }
S2_TEST(UpstreamDoorCollision) { DoorCollision(); }
S2_TEST(UpstreamDoorSwingDirection, Game()) { DoorSwingDirection(t.Database(),t.Resources()); }
S2_TEST(UpstreamDoorApproachHeading, Game()) { DoorApproachHeading(t.Database(),t.Resources()); }
S2_TEST(UpstreamDoorPathStop, Game()) { DoorPathStop(t.Database(),t.Resources()); }
S2_TEST(UpstreamDeferredAnimationCommand, Game()) { DeferredUnitScriptCommand(t.Database(),t.Resources()); }
S2_TEST(UpstreamDeferredDirectionCommand, Game()) { DeferredUnitScriptCommand(t.Database(),t.Resources(),DeferredScriptProducer::Direction); }
S2_TEST(UpstreamDeferredPoseCommand, Game()) { DeferredUnitScriptCommand(t.Database(),t.Resources(),DeferredScriptProducer::Pose); }
S2_TEST(UpstreamDeferredWishPoseCommand, Game()) { DeferredUnitScriptCommand(t.Database(),t.Resources(),DeferredScriptProducer::WishPose); }
S2_TEST(UpstreamDeferredShootModeCommand, Game()) { DeferredUnitScriptCommand(t.Database(),t.Resources(),DeferredScriptProducer::ShootMode); }
S2_TEST(UpstreamDeferredReloadCommand, Game()) { DeferredUnitScriptCommand(t.Database(),t.Resources(),DeferredScriptProducer::Reload); }
S2_TEST(UpstreamDeferredWeaponActivationCommand, Game())
{
    DeferredUnitScriptCommand(t.Database(),t.Resources(),DeferredScriptProducer::ActivateWeapon);
}
S2_TEST(UpstreamDeferredHideCommand, Game()) { DeferredUnitScriptCommand(t.Database(),t.Resources(),DeferredScriptProducer::Hide); }
S2_TEST(UpstreamDeferredCreateActivateCommand, Game()) { DeferredCreateAndActivateItem(t.Database(),t.Resources()); }
S2_TEST(UpstreamDeferredTakeObjectCommand, Game()) { DeferredTakeObject(t.Database(),t.Resources()); }
S2_TEST(UpstreamDeferredShootCommand, Game()) { DeferredScriptShot(t.Database(),t.Resources()); }
S2_TEST(UpstreamDeferredShootPrepareCommand, Game()) { DeferredScriptShot(t.Database(),t.Resources(),true); }
S2_TEST(UpstreamDeferredFlyWaypointCommand, Game()) { DeferredWaypointCommand(t.Database(),t.Resources()); }
S2_TEST(UpstreamDeferredAttackWaypointCommand, Game()) { DeferredWaypointCommand(t.Database(),t.Resources(),false); }
S2_TEST(UpstreamDeferredTakeCorpseCommand, Game()) { DeferredCorpseCommand(t.Database(),t.Resources()); }
S2_TEST(UpstreamDeferredDropCorpseCommand, Game()) { DeferredCorpseCommand(t.Database(),t.Resources(),true); }
S2_TEST(UpstreamDeferredLeavePKCommand, Game()) { DeferredPKCommand(t.Database(),t.Resources()); }
S2_TEST(UpstreamDeferredWearPKCommand, Game()) { DeferredPKCommand(t.Database(),t.Resources(),false); }
S2_TEST(UpstreamEmptyPKRouteLookup, Game()) { DeferredPKCommand(t.Database(),t.Resources(),false,true); }
S2_TEST(UpstreamDeferredScriptCommandOrder, Game()) { DeferredUnitScriptCommand(t.Database(),t.Resources(),DeferredScriptProducer::ShootMode,true); }
S2_TEST(UpstreamScriptDrawWeaponSlot, Game()) { ScriptDrawWeaponSlot(t.Database(),t.Resources()); }
S2_TEST(UpstreamDeferredDrawWeaponCommand, Game()) { ScriptDrawWeaponSlot(t.Database(),t.Resources(),true); }
S2_TEST(UpstreamDeferredDrawGrenadeCommand, Game()) { ScriptDrawWeaponSlot(t.Database(),t.Resources(),true,true); }
S2_TEST(UpstreamScriptHeldGrenadeActivation, Game()) { ScriptHeldGrenadeActivation(t.Database(),t.Resources()); }
S2_TEST(UpstreamForcedActionRecalc, Game()) { ForcedActionRecalc(t.Database(),t.Resources()); }
S2_TEST(UpstreamOverlappingDoors) { OverlappingDoors(); }
S2_TEST(UpstreamAISelectedReloadAvailability, Game()) { AISelectedReloadActionCost(t.Database(),t.Resources(),false); }
S2_TEST(UpstreamAISelectedReloadSpend, Game()) { AISelectedReloadActionCost(t.Database(),t.Resources(),true); }
S2_TEST(UpstreamRetailReloadActionCost, Database()) { RetailReloadActionCost(t.Database()); }
S2_TEST(UpstreamGlobalGameDifficulty, Database().UserProfile()) { GlobalGameDifficulty(t.Database()); }
S2_TEST(UpstreamWeaponFamiliarity) { WeaponFamiliarity(); }
S2_TEST(UpstreamClueSlots) { ClueSlotSelection(); }
S2_TEST(UpstreamConclusions, Game().InGameDirectory().Timeout(60)) { ConclusionRouting(t.Database(), t.Resources()); }
S2_TEST(UpstreamPKPlacement) { PKPlacement(); }
S2_TEST(UpstreamCriticalIDs, Database()) { CriticalIDs(t.Database()); }
S2_TEST(UpstreamCorpseTargetInformation, Game()) { CorpseTargetInformation(t.Database(),t.Resources()); }
S2_TEST(UpstreamMountedGunEligibility, Game()) { MountedGunEligibility(t.Database(),t.Resources()); }
S2_TEST(UpstreamUnitDiplomacyIdentity, Game()) { UnitDiplomacyIdentity(t.Database(),t.Resources()); }
S2_TEST(UpstreamCoverPerkMultiplier, Game()) { CoverPerkMultiplier(t.Database(),t.Resources()); }
S2_TEST(UpstreamMovingTargetPerk, Game()) { MovingTargetPerk(t.Database(),t.Resources()); }
S2_TEST(UpstreamAttackerLevelCriticalRolls, Database()) { AttackerLevelCriticalRolls(t.Database()); }
S2_TEST(UpstreamHeadBodyDamage, Database()) { HeadBodyDamage(t.Database()); }
S2_TEST(UpstreamFreshSkillModifierValues, Database()) { FreshSkillModifierValues(t.Database()); }
S2_TEST(UpstreamRepairOrderEmpty, Game()) { RepairOrderGate(t.Database(),t.Resources(),0); }
S2_TEST(UpstreamRepairOrderWorn, Game()) { RepairOrderGate(t.Database(),t.Resources(),1); }
S2_TEST(UpstreamRepairOrderHealthy, Game()) { RepairOrderGate(t.Database(),t.Resources(),2); }
S2_TEST(UpstreamRepairOrderFar, Game()) { RepairOrderGate(t.Database(),t.Resources(),3); }
S2_TEST(UpstreamRepairOrderInner, Game()) { RepairOrderGate(t.Database(),t.Resources(),4); }
S2_TEST(UpstreamRepairOrderLowSkill, Game()) { RepairOrderGate(t.Database(),t.Resources(),5); }
S2_TEST(UpstreamRepairOrderMissingPerk, Game()) { RepairOrderGate(t.Database(),t.Resources(),6); }
S2_TEST(UpstreamRepairOrderMissingKit, Game()) { RepairOrderGate(t.Database(),t.Resources(),7); }
S2_TEST(UpstreamRepairOrderWrongTarget, Game()) { RepairOrderGate(t.Database(),t.Resources(),8); }
S2_TEST(UpstreamRepairOrderNoTarget, Game()) { RepairOrderGate(t.Database(),t.Resources(),9); }
S2_TEST(UpstreamRepairOrderHealthyWorn, Game()) { RepairOrderGate(t.Database(),t.Resources(),10); }
S2_TEST(UpstreamRepairOrderHostile, Game()) { RepairOrderGate(t.Database(),t.Resources(),11); }
S2_TEST(UpstreamRepairOrderExhausted, Game()) { RepairOrderGate(t.Database(),t.Resources(),12); }
S2_TEST(UpstreamRepairOrderMedicineOnPK, Game()) { RepairOrderGate(t.Database(),t.Resources(),13); }
S2_TEST(UpstreamRepairOrderFinal, Game()) { RepairOrderGate(t.Database(),t.Resources(),14); }
S2_TEST(UpstreamRepairOrderNonIntegral, Game()) { RepairOrderGate(t.Database(),t.Resources(),15); }
S2_TEST(UpstreamRepairOrderInactive, Game()) { RepairOrderGate(t.Database(),t.Resources(),16); }
S2_TEST(UpstreamRepairPreparationDedicated, Game()) { RepairOrderGate(t.Database(),t.Resources(),17); }
S2_TEST(UpstreamRepairPreparationOrdinary, Game()) { RepairOrderGate(t.Database(),t.Resources(),18); }
S2_TEST(UpstreamRepairPreparationMedicalControl, Game()) { RepairOrderGate(t.Database(),t.Resources(),19); }
S2_TEST(UpstreamRepairActionEmpty, Game()) { RepairOrderGate(t.Database(),t.Resources(),0,0); }
S2_TEST(UpstreamRepairActionWorn, Game()) { RepairOrderGate(t.Database(),t.Resources(),1,1); }
S2_TEST(UpstreamRepairActionSmallEmpty, Game()) { RepairOrderGate(t.Database(),t.Resources(),0,2); }
S2_TEST(UpstreamRepairActionSmallWorn, Game()) { RepairOrderGate(t.Database(),t.Resources(),1,3); }
S2_TEST(UpstreamRepairActionBudgetEmpty, Game()) { RepairOrderGate(t.Database(),t.Resources(),0,4); }
S2_TEST(UpstreamRepairActionBudgetWorn, Game()) { RepairOrderGate(t.Database(),t.Resources(),1,5); }
S2_TEST(UpstreamRepairActionOrdinaryKit, Game()) { RepairOrderGate(t.Database(),t.Resources(),0,6); }
S2_TEST(UpstreamRepairActionHealthyInFlight, Game()) { RepairOrderGate(t.Database(),t.Resources(),0,7); }
S2_TEST(UpstreamRepairActionMissingInFlight, Game()) { RepairOrderGate(t.Database(),t.Resources(),0,8); }
S2_TEST(UpstreamRepairFinishDedicatedEmpty, Game()) { RepairOrderGate(t.Database(),t.Resources(),0,0,0); }
S2_TEST(UpstreamRepairFinishDedicatedWorn, Game()) { RepairOrderGate(t.Database(),t.Resources(),1,1,1); }
S2_TEST(UpstreamRepairFinishOrdinary, Game()) { RepairOrderGate(t.Database(),t.Resources(),0,6,2); }
S2_TEST(UpstreamRepairFinishCancelDedicated, Game()) { RepairOrderGate(t.Database(),t.Resources(),0,4,3); }
S2_TEST(UpstreamRepairFinishCancelOrdinary, Game()) { RepairOrderGate(t.Database(),t.Resources(),0,6,4); }
S2_TEST(UpstreamRepairFinishLastDedicated, Game()) { RepairOrderGate(t.Database(),t.Resources(),0,0,5); }
S2_TEST(UpstreamRepairFinishLastOrdinary, Game()) { RepairOrderGate(t.Database(),t.Resources(),0,6,6); }
S2_TEST(UpstreamWoundHealerPerkSmall, Game()) { WoundHealerPerk(t.Database(),t.Resources(),0); }
S2_TEST(UpstreamWoundHealerPerkBudget, Game()) { WoundHealerPerk(t.Database(),t.Resources(),1); }
S2_TEST(UpstreamWoundHealerPerkWithoutSmall, Game()) { WoundHealerPerk(t.Database(),t.Resources(),2); }
S2_TEST(UpstreamWoundHealerPerkWithoutBudget, Game()) { WoundHealerPerk(t.Database(),t.Resources(),3); }
S2_TEST(UpstreamWoundHealerPerkPartlyDressed, Game()) { WoundHealerPerk(t.Database(),t.Resources(),4); }
S2_TEST(UpstreamWoundSpeedPerkSmall, Game()) { WoundHealerPerk(t.Database(),t.Resources(),0,true); }
S2_TEST(UpstreamWoundSpeedPerkBudget, Game()) { WoundHealerPerk(t.Database(),t.Resources(),1,true); }
S2_TEST(UpstreamWoundSpeedPerkWithoutSmall, Game()) { WoundHealerPerk(t.Database(),t.Resources(),2,true); }
S2_TEST(UpstreamWoundSpeedPerkWithoutBudget, Game()) { WoundHealerPerk(t.Database(),t.Resources(),3,true); }
S2_TEST(UpstreamWoundSpeedPerkPartlyDressed, Game()) { WoundHealerPerk(t.Database(),t.Resources(),4,true); }
S2_TEST(UpstreamWoundSpeedPerkCriticalFirstControl, Game()) { WoundHealerPerk(t.Database(),t.Resources(),5,true); }
S2_TEST(UpstreamWoundSpeedPerkCombinedStrength, Game()) { WoundHealerPerk(t.Database(),t.Resources(),6,true); }
S2_TEST(UpstreamWoundSpeedPerkFreeSmallControl, Game()) { WoundHealerPerk(t.Database(),t.Resources(),7,true); }
S2_TEST(UpstreamTreatmentAckAboveHalf, Game()) { TreatmentResultAck(t.Database(),t.Resources(),0); }
S2_TEST(UpstreamTreatmentAckExactHalf, Game()) { TreatmentResultAck(t.Database(),t.Resources(),1); }
S2_TEST(UpstreamTreatmentAckBelowHalf, Game()) { TreatmentResultAck(t.Database(),t.Resources(),2); }
S2_TEST(UpstreamTreatmentAckSpentPatientAP, Game()) { TreatmentResultAck(t.Database(),t.Resources(),3); }
S2_TEST(UpstreamTreatmentAckSelf, Game()) { TreatmentResultAck(t.Database(),t.Resources(),4); }
S2_TEST(UpstreamTreatmentAckPriorDressing, Game()) { TreatmentResultAck(t.Database(),t.Resources(),5); }
S2_TEST(UpstreamTreatmentAckCriticalPending, Game()) { TreatmentResultAck(t.Database(),t.Resources(),6); }
S2_TEST(UpstreamTreatmentAckCriticalRemoved, Game()) { TreatmentResultAck(t.Database(),t.Resources(),7); }
S2_TEST(UpstreamTreatmentAckCriticalComplete, Game()) { TreatmentResultAck(t.Database(),t.Resources(),8); }
S2_TEST(UpstreamTreatmentAckRepairAboveHalf, Game()) { RepairOrderGate(t.Database(),t.Resources(),1,1,-1,0); }
S2_TEST(UpstreamTreatmentAckRepairExactHalf, Game()) { RepairOrderGate(t.Database(),t.Resources(),1,1,-1,1); }
S2_TEST(UpstreamTreatmentAckRepairBelowHalf, Game()) { RepairOrderGate(t.Database(),t.Resources(),1,1,-1,2); }
S2_TEST(UpstreamTreatmentAckRepairSpentPilotAP, Game()) { RepairOrderGate(t.Database(),t.Resources(),1,1,-1,3); }
S2_TEST(UpstreamTreatmentAckRepairEmptySilent, Game()) { RepairOrderGate(t.Database(),t.Resources(),0,0,-1,4); }
S2_TEST(UpstreamNonUniformAttachmentGrenade, Game()) { NonUniformAttachment(t.Database(),t.Resources(),0); }
S2_TEST(UpstreamNonUniformAttachmentGun, Game()) { NonUniformAttachment(t.Database(),t.Resources(),1); }
S2_TEST(UpstreamNonUniformAttachmentHeavy, Game()) { NonUniformAttachment(t.Database(),t.Resources(),2); }
S2_TEST(UpstreamNonUniformAttachmentCarriedHeavy, Game()) { NonUniformAttachment(t.Database(),t.Resources(),3); }
S2_TEST(UpstreamNonUniformAttachmentHidden, Game()) { NonUniformAttachment(t.Database(),t.Resources(),4); }
S2_TEST(UpstreamNonUniformAttachmentInactive, Game()) { NonUniformAttachment(t.Database(),t.Resources(),5); }
S2_TEST(UpstreamNonUniformAttachmentEmpty, Game()) { NonUniformAttachment(t.Database(),t.Resources(),6); }
S2_TEST(UpstreamNonUniformAttachmentUniformGrenade, Game()) { NonUniformAttachment(t.Database(),t.Resources(),7); }
S2_TEST(UpstreamNonUniformAttachmentUniformGun, Game()) { NonUniformAttachment(t.Database(),t.Resources(),8); }
S2_TEST(UpstreamNonUniformAttachmentUniformCarriedHeavy, Game()) { NonUniformAttachment(t.Database(),t.Resources(),9); }
S2_TEST(UpstreamNonUniformAttachmentUniformHidden, Game()) { NonUniformAttachment(t.Database(),t.Resources(),10); }
S2_TEST(UpstreamNonUniformAttachmentDetachGrenade, Game()) { NonUniformAttachment(t.Database(),t.Resources(),11); }
S2_TEST(UpstreamNonUniformAttachmentUniformDetachGrenade, Game()) { NonUniformAttachment(t.Database(),t.Resources(),12); }
S2_TEST(UpstreamNonUniformAttachmentDetachGun, Game()) { NonUniformAttachment(t.Database(),t.Resources(),13); }
S2_TEST(UpstreamNonUniformAttachmentDetachEmpty, Game()) { NonUniformAttachment(t.Database(),t.Resources(),14); }
S2_TEST(UpstreamNonUniformAttachmentUniformEmpty, Game()) { NonUniformAttachment(t.Database(),t.Resources(),15); }
S2_TEST(UpstreamPKRepairApproachEmpty0, Game()) { PKRepairApproach(t.Database(),t.Resources(),0); }
S2_TEST(UpstreamPKRepairApproachEmpty1, Game()) { PKRepairApproach(t.Database(),t.Resources(),1); }
S2_TEST(UpstreamPKRepairApproachEmpty2, Game()) { PKRepairApproach(t.Database(),t.Resources(),2); }
S2_TEST(UpstreamPKRepairApproachEmpty3, Game()) { PKRepairApproach(t.Database(),t.Resources(),3); }
S2_TEST(UpstreamPKRepairApproachEmpty4, Game()) { PKRepairApproach(t.Database(),t.Resources(),4); }
S2_TEST(UpstreamPKRepairApproachEmpty5, Game()) { PKRepairApproach(t.Database(),t.Resources(),5); }
S2_TEST(UpstreamPKRepairApproachEmpty6, Game()) { PKRepairApproach(t.Database(),t.Resources(),6); }
S2_TEST(UpstreamPKRepairApproachEmpty7, Game()) { PKRepairApproach(t.Database(),t.Resources(),7); }
S2_TEST(UpstreamPKRepairApproachWorn0, Game()) { PKRepairApproach(t.Database(),t.Resources(),8); }
S2_TEST(UpstreamPKRepairApproachWorn1, Game()) { PKRepairApproach(t.Database(),t.Resources(),9); }
S2_TEST(UpstreamPKRepairApproachWorn2, Game()) { PKRepairApproach(t.Database(),t.Resources(),10); }
S2_TEST(UpstreamPKRepairApproachWorn3, Game()) { PKRepairApproach(t.Database(),t.Resources(),11); }
S2_TEST(UpstreamPKRepairApproachWorn4, Game()) { PKRepairApproach(t.Database(),t.Resources(),12); }
S2_TEST(UpstreamPKRepairApproachWorn5, Game()) { PKRepairApproach(t.Database(),t.Resources(),13); }
S2_TEST(UpstreamPKRepairApproachWorn6, Game()) { PKRepairApproach(t.Database(),t.Resources(),14); }
S2_TEST(UpstreamPKRepairApproachWorn7, Game()) { PKRepairApproach(t.Database(),t.Resources(),15); }
S2_TEST(UpstreamPKRepairApproachFullEmpty, Game()) { PKRepairApproach(t.Database(),t.Resources(),16); }
S2_TEST(UpstreamPKRepairApproachFullWorn, Game()) { PKRepairApproach(t.Database(),t.Resources(),17); }
S2_TEST(UpstreamPKRepairApproachWrongKit, Game()) { PKRepairApproach(t.Database(),t.Resources(),18); }
S2_TEST(UpstreamPKRepairApproachEmptyKit, Game()) { PKRepairApproach(t.Database(),t.Resources(),19); }
S2_TEST(UpstreamProneMedicalApproachStandingNear, Game()) { ProneMedicalApproach(t.Database(),t.Resources(),0); }
S2_TEST(UpstreamProneMedicalApproachStandingWide, Game()) { ProneMedicalApproach(t.Database(),t.Resources(),1); }
S2_TEST(UpstreamProneMedicalApproachProneNear, Game()) { ProneMedicalApproach(t.Database(),t.Resources(),2); }
S2_TEST(UpstreamProneMedicalApproachProneWide, Game()) { ProneMedicalApproach(t.Database(),t.Resources(),3); }
S2_TEST(UpstreamProneMedicalApproachProneFar, Game()) { ProneMedicalApproach(t.Database(),t.Resources(),4); }
S2_TEST(UpstreamProneMedicalApproachCrouchWide, Game()) { ProneMedicalApproach(t.Database(),t.Resources(),5); }
S2_TEST(UpstreamProneMedicalApproachQualifiedProneWide, Game()) { ProneMedicalApproach(t.Database(),t.Resources(),6); }
S2_TEST(UpstreamProneMedicalApproachProneMedicStanding, Game()) { ProneMedicalApproach(t.Database(),t.Resources(),7); }
S2_TEST(UpstreamProneMedicalApproachBothProne, Game()) { ProneMedicalApproach(t.Database(),t.Resources(),8); }
S2_TEST(UpstreamAIMedicalCostBackpackBelow, Game()) { AISelectedMedicalCost(t.Database(),t.Resources(),0); }
S2_TEST(UpstreamAIMedicalCostBackpackExact, Game()) { AISelectedMedicalCost(t.Database(),t.Resources(),1); }
S2_TEST(UpstreamAIMedicalCostBackpackAbove, Game()) { AISelectedMedicalCost(t.Database(),t.Resources(),2); }
S2_TEST(UpstreamAIMedicalCostHeldBelow, Game()) { AISelectedMedicalCost(t.Database(),t.Resources(),3); }
S2_TEST(UpstreamAIMedicalCostHeldExact, Game()) { AISelectedMedicalCost(t.Database(),t.Resources(),4); }
S2_TEST(UpstreamAIMedicalCostBackpackSpend, Game()) { AISelectedMedicalCost(t.Database(),t.Resources(),5); }
S2_TEST(UpstreamAIMedicalCostHeldSpend, Game()) { AISelectedMedicalCost(t.Database(),t.Resources(),6); }
S2_TEST(UpstreamAIMedicalCostFreeZeroBudget, Game()) { AISelectedMedicalCost(t.Database(),t.Resources(),7); }
S2_TEST(UpstreamAIMedicalProbeBackpackCurrent, Game()) { AISelectedMedicalProbe(t.Database(),t.Resources(),0); }
S2_TEST(UpstreamAIMedicalProbeActiveCurrent, Game()) { AISelectedMedicalProbe(t.Database(),t.Resources(),1); }
S2_TEST(UpstreamAIMedicalProbeActivePlanned, Game()) { AISelectedMedicalProbe(t.Database(),t.Resources(),2); }
S2_TEST(UpstreamAIMedicalProbeBackpackPlanned, Game()) { AISelectedMedicalProbe(t.Database(),t.Resources(),3); }
S2_TEST(UpstreamAIMedicalProbeHealthy, Game()) { AISelectedMedicalProbe(t.Database(),t.Resources(),4); }
S2_TEST(UpstreamAIMedicalProbeMissingKit, Game()) { AISelectedMedicalProbe(t.Database(),t.Resources(),5); }
S2_TEST(UpstreamAIMedicalProbeEmptyKit, Game()) { AISelectedMedicalProbe(t.Database(),t.Resources(),6); }
S2_TEST(UpstreamAIMedicalProbePlannedFly, Game()) { AISelectedMedicalProbe(t.Database(),t.Resources(),7); }
S2_TEST(UpstreamAIMedicalProbePlannedInactive, Game()) { AISelectedMedicalProbe(t.Database(),t.Resources(),8); }
S2_TEST(UpstreamProneMedicalReachStandingNear, Game()) { ProneMedicalReach(t.Database(),t.Resources(),0); }
S2_TEST(UpstreamProneMedicalReachStandingWide, Game()) { ProneMedicalReach(t.Database(),t.Resources(),1); }
S2_TEST(UpstreamProneMedicalReachProneNear, Game()) { ProneMedicalReach(t.Database(),t.Resources(),2); }
S2_TEST(UpstreamProneMedicalReachProneWide, Game()) { ProneMedicalReach(t.Database(),t.Resources(),3); }
S2_TEST(UpstreamProneMedicalReachProneFar, Game()) { ProneMedicalReach(t.Database(),t.Resources(),4); }
S2_TEST(UpstreamProneMedicalReachCrouchedWide, Game()) { ProneMedicalReach(t.Database(),t.Resources(),5); }
S2_TEST(UpstreamProneMedicalReachPerk58ProneWide, Game()) { ProneMedicalReach(t.Database(),t.Resources(),6); }
S2_TEST(UpstreamProneMedicalReachProneMedicStandingPatient, Game()) { ProneMedicalReach(t.Database(),t.Resources(),7); }
S2_TEST(UpstreamProneMedicalReachBothProneWide, Game()) { ProneMedicalReach(t.Database(),t.Resources(),8); }
S2_TEST(UpstreamMedicalPoseStand, Game()) { MedicalOrderPose(t.Database(),t.Resources(),0); }
S2_TEST(UpstreamMedicalPoseCrouch, Game()) { MedicalOrderPose(t.Database(),t.Resources(),1); }
S2_TEST(UpstreamMedicalPoseProne, Game()) { MedicalOrderPose(t.Database(),t.Resources(),2); }
S2_TEST(UpstreamMedicalPoseFly, Game()) { MedicalOrderPose(t.Database(),t.Resources(),3); }
S2_TEST(UpstreamMedicalPoseInactive, Game()) { MedicalOrderPose(t.Database(),t.Resources(),4); }
S2_TEST(UpstreamMedicalPoseLadder, Game()) { MedicalOrderPose(t.Database(),t.Resources(),5); }
S2_TEST(UpstreamMedicalPosePerk58Fly, Game()) { MedicalOrderPose(t.Database(),t.Resources(),6); }
S2_TEST(UpstreamMedicalPosePerk58Inactive, Game()) { MedicalOrderPose(t.Database(),t.Resources(),7); }
S2_TEST(UpstreamMedicalPosePerk58Ladder, Game()) { MedicalOrderPose(t.Database(),t.Resources(),8); }
S2_TEST(UpstreamMedicalPosePerk58Stand, Game()) { MedicalOrderPose(t.Database(),t.Resources(),9); }
S2_TEST(UpstreamMedicalRequirementLowSkill, Game()) { MedicalRequirements(t.Database(),t.Resources(),0); }
S2_TEST(UpstreamMedicalRequirementSkillEquality, Game()) { MedicalRequirements(t.Database(),t.Resources(),1); }
S2_TEST(UpstreamMedicalRequirementModifierEquality, Game()) { MedicalRequirements(t.Database(),t.Resources(),2); }
S2_TEST(UpstreamMedicalRequirementBandageEquality, Game()) { MedicalRequirements(t.Database(),t.Resources(),3); }
S2_TEST(UpstreamMedicalRequirementRequiredPerk, Game()) { MedicalRequirements(t.Database(),t.Resources(),4); }
S2_TEST(UpstreamMedicalRequirementPerk58Bypass, Game()) { MedicalRequirements(t.Database(),t.Resources(),5); }
S2_TEST(UpstreamMedicalRequirementPerk58Repair, Game()) { MedicalRequirements(t.Database(),t.Resources(),6); }
S2_TEST(UpstreamMedicalRequirementEmptyPrecedence, Game()) { MedicalRequirements(t.Database(),t.Resources(),7); }
S2_TEST(UpstreamMedicalRequirementMissingKit, Game()) { MedicalRequirements(t.Database(),t.Resources(),8); }
S2_TEST(UpstreamMedicalRequirementUnrestrictedKit, Game()) { MedicalRequirements(t.Database(),t.Resources(),9); }
S2_TEST(UpstreamMedicalRequirementLowWithModifier, Game()) { MedicalRequirements(t.Database(),t.Resources(),10); }
S2_TEST(UpstreamMedicalEligibilityNormalHealthy, Game()) { MedicalEffectEligibility(t.Database(),t.Resources(),0); }
S2_TEST(UpstreamMedicalEligibilityNormalCurable, Game()) { MedicalEffectEligibility(t.Database(),t.Resources(),1); }
S2_TEST(UpstreamMedicalEligibilityNormalNoncurable, Game()) { MedicalEffectEligibility(t.Database(),t.Resources(),2); }
S2_TEST(UpstreamMedicalEligibilityNormalWound, Game()) { MedicalEffectEligibility(t.Database(),t.Resources(),3); }
S2_TEST(UpstreamMedicalEligibilityCriticalFirstHealthy, Game()) { MedicalEffectEligibility(t.Database(),t.Resources(),4); }
S2_TEST(UpstreamMedicalEligibilityCriticalFirstCurable, Game()) { MedicalEffectEligibility(t.Database(),t.Resources(),5); }
S2_TEST(UpstreamMedicalEligibilityCriticalFirstNoncurable, Game()) { MedicalEffectEligibility(t.Database(),t.Resources(),6); }
S2_TEST(UpstreamMedicalEligibilityPenaltyHealthy, Game()) { MedicalEffectEligibility(t.Database(),t.Resources(),7); }
S2_TEST(UpstreamMedicalEligibilityPenaltyNoncurable, Game()) { MedicalEffectEligibility(t.Database(),t.Resources(),8); }
S2_TEST(UpstreamMedicalEligibilityPenaltyCurable, Game()) { MedicalEffectEligibility(t.Database(),t.Resources(),9); }
S2_TEST(UpstreamMedicalEligibilityBloodStopHealthy, Game()) { MedicalEffectEligibility(t.Database(),t.Resources(),10); }
S2_TEST(UpstreamMedicalEligibilityBloodStopOtherCritical, Game()) { MedicalEffectEligibility(t.Database(),t.Resources(),11); }
S2_TEST(UpstreamMedicalEligibilityBloodStopBleeding, Game()) { MedicalEffectEligibility(t.Database(),t.Resources(),12); }
S2_TEST(UpstreamMedicalEligibilityBoostPreventive, Game()) { MedicalEffectEligibility(t.Database(),t.Resources(),13); }
S2_TEST(UpstreamMedicalEligibilityTempStopPreventive, Game()) { MedicalEffectEligibility(t.Database(),t.Resources(),14); }
S2_TEST(UpstreamMedicalEligibilityWoundKitModifier, Game()) { MedicalEffectEligibility(t.Database(),t.Resources(),15); }
S2_TEST(UpstreamMedicalEligibilityEmptyKit, Game()) { MedicalEffectEligibility(t.Database(),t.Resources(),16); }
S2_TEST(UpstreamMedicalEligibilityMissingKit, Game()) { MedicalEffectEligibility(t.Database(),t.Resources(),17); }
S2_TEST(UpstreamMedicalEligibilityHostile, Game()) { MedicalEffectEligibility(t.Database(),t.Resources(),18); }
S2_TEST(UpstreamMedicalEligibilityWoundQuotaEquality, Game()) { MedicalEffectEligibility(t.Database(),t.Resources(),19); }
S2_TEST(UpstreamMedicalEligibilityPenaltyWoundOnly, Game()) { MedicalEffectEligibility(t.Database(),t.Resources(),20); }
S2_TEST(UpstreamMedicalEligibilityNormalHardCritical, Game()) { MedicalEffectEligibility(t.Database(),t.Resources(),21); }
S2_TEST(UpstreamMedicalEligibilityPenaltySuspended, Game()) { MedicalEffectEligibility(t.Database(),t.Resources(),22); }
S2_TEST(UpstreamMedicalEligibilityNormalMixedCriticals, Game()) { MedicalEffectEligibility(t.Database(),t.Resources(),23); }
S2_TEST(UpstreamMedicalEligibilityNormalFullyDressed, Game()) { MedicalEffectEligibility(t.Database(),t.Resources(),24); }
S2_TEST(UpstreamRepairPlannerSmall, Game()) { RepairPlanner(t.Database(),t.Resources(),0); }
S2_TEST(UpstreamRepairPlannerFull, Game()) { RepairPlanner(t.Database(),t.Resources(),1); }
S2_TEST(UpstreamRepairPlannerLimitedAP, Game()) { RepairPlanner(t.Database(),t.Resources(),2); }
S2_TEST(UpstreamRepairPlannerHealthy, Game()) { RepairPlanner(t.Database(),t.Resources(),3); }
S2_TEST(UpstreamRepairPlannerCapacity, Game()) { RepairPlanner(t.Database(),t.Resources(),4); }
S2_TEST(UpstreamRepairKindSmall, Game()) { RepairKindImport(t.Database(),t.Resources(),0); }
S2_TEST(UpstreamRepairKindLarge, Game()) { RepairKindImport(t.Database(),t.Resources(),1); }
S2_TEST(UpstreamRepairKindControls, Game()) { RepairKindImport(t.Database(),t.Resources(),2); }
S2_TEST(UpstreamCriticalFirstImport, Game()) { CriticalFirstImport(t.Database(),t.Resources()); }
S2_TEST(UpstreamCriticalFirstPriority, Game()) { TimedCriticalTreatment(t.Database(),t.Resources(),25); }
S2_TEST(UpstreamCriticalFirstFallback, Game()) { TimedCriticalTreatment(t.Database(),t.Resources(),26); }
S2_TEST(UpstreamCriticalFirstNormalControl, Game()) { TimedCriticalTreatment(t.Database(),t.Resources(),27); }
S2_TEST(UpstreamPatientDCPerkExtended, Game()) { TimedCriticalTreatment(t.Database(),t.Resources(),20); }
S2_TEST(UpstreamPatientDCPerkWithoutPerk, Game()) { TimedCriticalTreatment(t.Database(),t.Resources(),21); }
S2_TEST(UpstreamPatientDCPerkTooHard, Game()) { TimedCriticalTreatment(t.Database(),t.Resources(),22); }
S2_TEST(UpstreamPatientDCPerkLegacyLimit, Game()) { TimedCriticalTreatment(t.Database(),t.Resources(),23); }
S2_TEST(UpstreamPatientDCPerkExactLimit, Game()) { TimedCriticalTreatment(t.Database(),t.Resources(),24); }
S2_TEST(UpstreamCriticalDCPerkExtended, Game()) { TimedCriticalTreatment(t.Database(),t.Resources(),15); }
S2_TEST(UpstreamCriticalDCPerkWithoutPerk, Game()) { TimedCriticalTreatment(t.Database(),t.Resources(),16); }
S2_TEST(UpstreamCriticalDCPerkTooHard, Game()) { TimedCriticalTreatment(t.Database(),t.Resources(),17); }
S2_TEST(UpstreamCriticalDCPerkLegacyLimit, Game()) { TimedCriticalTreatment(t.Database(),t.Resources(),18); }
S2_TEST(UpstreamCriticalDCPerkExactLimit, Game()) { TimedCriticalTreatment(t.Database(),t.Resources(),19); }
S2_TEST(UpstreamTimedCriticalLong, Game()) { TimedCriticalTreatment(t.Database(),t.Resources(),0); }
S2_TEST(UpstreamTimedCriticalSaved, Game()) { TimedCriticalTreatment(t.Database(),t.Resources(),1); }
S2_TEST(UpstreamTimedCriticalShort, Game()) { TimedCriticalTreatment(t.Database(),t.Resources(),2); }
S2_TEST(UpstreamTimedCriticalTooHard, Game()) { TimedCriticalTreatment(t.Database(),t.Resources(),3); }
S2_TEST(UpstreamTimedCriticalNoCritical, Game()) { TimedCriticalTreatment(t.Database(),t.Resources(),4); }
S2_TEST(UpstreamTimedCriticalFastPerk, Game()) { TimedCriticalTreatment(t.Database(),t.Resources(),5); }
S2_TEST(UpstreamTimedCriticalMissingKit, Game()) { TimedCriticalTreatment(t.Database(),t.Resources(),6); }
S2_TEST(UpstreamTimedCriticalCancel, Game()) { TimedCriticalTreatment(t.Database(),t.Resources(),7); }
S2_TEST(UpstreamTimedCriticalWoundsFirst, Game()) { TimedCriticalTreatment(t.Database(),t.Resources(),9); }
S2_TEST(UpstreamTimedCriticalNormalFallback, Game()) { TimedCriticalTreatment(t.Database(),t.Resources(),10); }
S2_TEST(UpstreamTimedCriticalBleedingPerk, Game()) { TimedCriticalTreatment(t.Database(),t.Resources(),12); }
S2_TEST(UpstreamTimedCriticalBleedingGate, Game()) { TimedCriticalTreatment(t.Database(),t.Resources(),13); }
S2_TEST(UpstreamTimedCriticalOtherLocation, Game()) { TimedCriticalTreatment(t.Database(),t.Resources(),14); }
S2_TEST(UpstreamCriticalHealAwardOne, Game()) { HealingMedalAwards(t.Database(),t.Resources(),0,true); }
S2_TEST(UpstreamCriticalHealAwardTwoLocations, Game()) { HealingMedalAwards(t.Database(),t.Resources(),1,true); }
S2_TEST(UpstreamCriticalHealAwardSelf, Game()) { HealingMedalAwards(t.Database(),t.Resources(),2,true); }
S2_TEST(UpstreamCriticalHealAwardNoBleeding, Game()) { HealingMedalAwards(t.Database(),t.Resources(),3,true); }
S2_TEST(UpstreamCriticalHealAwardMissingKit, Game()) { HealingMedalAwards(t.Database(),t.Resources(),4,true); }
S2_TEST(UpstreamCriticalHealAwardHostile, Game()) { HealingMedalAwards(t.Database(),t.Resources(),5,true); }
S2_TEST(UpstreamCriticalHealAwardDisabledNPC, Game()) { HealingMedalAwards(t.Database(),t.Resources(),6,true); }
S2_TEST(UpstreamCriticalHealAwardBothActors, Game()) { HealingMedalAwards(t.Database(),t.Resources(),7,true); }
S2_TEST(UpstreamCriticalHealAwardZeroDC, Game()) { HealingMedalAwards(t.Database(),t.Resources(),8,true); }
S2_TEST(UpstreamCriticalHealAwardOtherCritical, Game()) { HealingMedalAwards(t.Database(),t.Resources(),9,true); }
S2_TEST(UpstreamWoundPatientPerkSmall, Game()) { HealingMedalAwards(t.Database(),t.Resources(),9); }
S2_TEST(UpstreamWoundPatientPerkLarge, Game()) { HealingMedalAwards(t.Database(),t.Resources(),10); }
S2_TEST(UpstreamWoundPatientPerkWithoutSmall, Game()) { HealingMedalAwards(t.Database(),t.Resources(),11); }
S2_TEST(UpstreamWoundPatientPerkWithoutLarge, Game()) { HealingMedalAwards(t.Database(),t.Resources(),12); }
S2_TEST(UpstreamWoundPatientPerkPartlyDressed, Game()) { HealingMedalAwards(t.Database(),t.Resources(),13); }
S2_TEST(UpstreamAuthoredCapacitySmall, Game()) { HealingMedalAwards(t.Database(),t.Resources(),8,false,false,false,1); }
S2_TEST(UpstreamAuthoredCapacityBandage, Game()) { HealingMedalAwards(t.Database(),t.Resources(),8,false,false,false,6); }
S2_TEST(UpstreamWoundCapacityPlan, Game()) { WoundCapacityPlan(t.Database(),t.Resources()); }
S2_TEST(UpstreamWoundCompleteOne, Game()) { HealingMedalAwards(t.Database(),t.Resources(),0,false,false,true); }
S2_TEST(UpstreamWoundCompleteSeveral, Game()) { HealingMedalAwards(t.Database(),t.Resources(),1,false,false,true); }
S2_TEST(UpstreamWoundCompleteSelf, Game()) { HealingMedalAwards(t.Database(),t.Resources(),2,false,false,true); }
S2_TEST(UpstreamWoundCompleteAlreadyDressed, Game()) { HealingMedalAwards(t.Database(),t.Resources(),3,false,false,true); }
S2_TEST(UpstreamWoundCompletePartlyDressed, Game()) { HealingMedalAwards(t.Database(),t.Resources(),7,false,false,true); }
S2_TEST(UpstreamWoundCompletePending, Game()) { HealingMedalAwards(t.Database(),t.Resources(),8,false,false,true); }
S2_TEST(UpstreamWoundBudgetOne, Game()) { HealingMedalAwards(t.Database(),t.Resources(),0,false,true); }
S2_TEST(UpstreamWoundBudgetSeveral, Game()) { HealingMedalAwards(t.Database(),t.Resources(),1,false,true); }
S2_TEST(UpstreamWoundBudgetSelf, Game()) { HealingMedalAwards(t.Database(),t.Resources(),2,false,true); }
S2_TEST(UpstreamWoundBudgetAlreadyDressed, Game()) { HealingMedalAwards(t.Database(),t.Resources(),3,false,true); }
S2_TEST(UpstreamWoundBudgetPartlyDressed, Game()) { HealingMedalAwards(t.Database(),t.Resources(),7,false,true); }
S2_TEST(UpstreamHealingWoundAwardOne, Game()) { HealingMedalAwards(t.Database(),t.Resources(),0); }
S2_TEST(UpstreamHealingWoundAwardSeveral, Game()) { HealingMedalAwards(t.Database(),t.Resources(),1); }
S2_TEST(UpstreamHealingWoundAwardSelf, Game()) { HealingMedalAwards(t.Database(),t.Resources(),2); }
S2_TEST(UpstreamHealingWoundAwardZero, Game()) { HealingMedalAwards(t.Database(),t.Resources(),3); }
S2_TEST(UpstreamHealingWoundAwardMissingKit, Game()) { HealingMedalAwards(t.Database(),t.Resources(),4); }
S2_TEST(UpstreamHealingWoundAwardHostile, Game()) { HealingMedalAwards(t.Database(),t.Resources(),5); }
S2_TEST(UpstreamHealingWoundAwardDisabledNPC, Game()) { HealingMedalAwards(t.Database(),t.Resources(),6); }
S2_TEST(UpstreamHealingWoundAwardClamped, Game()) { HealingMedalAwards(t.Database(),t.Resources(),7); }
S2_TEST(UpstreamPenaltyTreatmentRecipient, Game()) { PenaltyTreatment(t.Database(),t.Resources(),0); }
S2_TEST(UpstreamPenaltyTreatmentPatientOnly, Game()) { PenaltyTreatment(t.Database(),t.Resources(),1); }
S2_TEST(UpstreamPenaltyTreatmentSelf, Game()) { PenaltyTreatment(t.Database(),t.Resources(),2); }
S2_TEST(UpstreamPenaltyTreatmentExpiry, Game()) { PenaltyTreatment(t.Database(),t.Resources(),3); }
S2_TEST(UpstreamPenaltyTreatmentMissingKit, Game()) { PenaltyTreatment(t.Database(),t.Resources(),4); }
S2_TEST(UpstreamPenaltyTreatmentHostile, Game()) { PenaltyTreatment(t.Database(),t.Resources(),5); }
S2_TEST(UpstreamPenaltyTreatmentWeapon, Game()) { PenaltyTreatment(t.Database(),t.Resources(),6); }
S2_TEST(UpstreamPenaltyTreatmentDurationPerk, Game()) { PenaltyTreatment(t.Database(),t.Resources(),7); }
S2_TEST(UpstreamPenaltyTreatmentSaved, Game()) { PenaltyTreatment(t.Database(),t.Resources(),8); }
S2_TEST(UpstreamPenaltyTreatmentNoCritical, Game()) { PenaltyTreatment(t.Database(),t.Resources(),9); }
S2_TEST(UpstreamTemporaryBleedingBoth, Game()) { BleedingTreatmentRecipient(t.Database(),t.Resources(),0,true); }
S2_TEST(UpstreamTemporaryBleedingPatientOnly, Game()) { BleedingTreatmentRecipient(t.Database(),t.Resources(),1,true); }
S2_TEST(UpstreamTemporaryBleedingSelf, Game()) { BleedingTreatmentRecipient(t.Database(),t.Resources(),2,true); }
S2_TEST(UpstreamTemporaryBleedingOtherCritical, Game()) { BleedingTreatmentRecipient(t.Database(),t.Resources(),3,true); }
S2_TEST(UpstreamTemporaryBleedingMissingKit, Game()) { BleedingTreatmentRecipient(t.Database(),t.Resources(),4,true); }
S2_TEST(UpstreamTemporaryBleedingHostile, Game()) { BleedingTreatmentRecipient(t.Database(),t.Resources(),5,true); }
S2_TEST(UpstreamTemporaryBleedingWeapon, Game()) { BleedingTreatmentRecipient(t.Database(),t.Resources(),6,true); }
S2_TEST(UpstreamTemporaryBleedingRepeat, Game()) { BleedingTreatmentRecipient(t.Database(),t.Resources(),7,true); }
S2_TEST(UpstreamTemporaryBleedingSaved, Game()) { BleedingTreatmentRecipient(t.Database(),t.Resources(),8,true); }
S2_TEST(UpstreamBleedingRecipientBoth, Game()) { BleedingTreatmentRecipient(t.Database(),t.Resources(),0); }
S2_TEST(UpstreamBleedingRecipientPatientOnly, Game()) { BleedingTreatmentRecipient(t.Database(),t.Resources(),1); }
S2_TEST(UpstreamBleedingRecipientSelf, Game()) { BleedingTreatmentRecipient(t.Database(),t.Resources(),2); }
S2_TEST(UpstreamBleedingRecipientOtherCritical, Game()) { BleedingTreatmentRecipient(t.Database(),t.Resources(),3); }
S2_TEST(UpstreamBleedingRecipientMissingKit, Game()) { BleedingTreatmentRecipient(t.Database(),t.Resources(),4); }
S2_TEST(UpstreamBleedingRecipientHostile, Game()) { BleedingTreatmentRecipient(t.Database(),t.Resources(),5); }
S2_TEST(UpstreamBleedingRecipientWeapon, Game()) { BleedingTreatmentRecipient(t.Database(),t.Resources(),6); }
S2_TEST(UpstreamCriticalCureGateNoBleedingBypass, Database()) { CriticalCureGate(t.Database(),7); }
S2_TEST(UpstreamCriticalCureGateNoBypassHighDC, Database()) { CriticalCureGate(t.Database(),8); }
S2_TEST(UpstreamCriticalCureGateWoundSuspension, Database()) { CriticalCureGate(t.Database(),0); }
S2_TEST(UpstreamCriticalCureGatePatient, Database()) { CriticalCureGate(t.Database(),1); }
S2_TEST(UpstreamCriticalCureGateBleeding, Database()) { CriticalCureGate(t.Database(),2); }
S2_TEST(UpstreamCriticalCureGateEligible, Database()) { CriticalCureGate(t.Database(),3); }
S2_TEST(UpstreamCriticalCureGateHighDC, Database()) { CriticalCureGate(t.Database(),4); }
S2_TEST(UpstreamCriticalCureGateSuspendEligible, Database()) { CriticalCureGate(t.Database(),5); }
S2_TEST(UpstreamCriticalCureGateEmpty, Database()) { CriticalCureGate(t.Database(),6); }
S2_TEST(UpstreamHealWoundRefreshFull, Database()) { HealWoundRefresh(t.Database(),0); }
S2_TEST(UpstreamHealWoundRefreshPartial, Database()) { HealWoundRefresh(t.Database(),1); }
S2_TEST(UpstreamHealWoundRefreshAfterCriticals, Database()) { HealWoundRefresh(t.Database(),2); }
S2_TEST(UpstreamHealWoundRefreshZero, Database()) { HealWoundRefresh(t.Database(),3); }
S2_TEST(UpstreamHealWoundRefreshHealthy, Database()) { HealWoundRefresh(t.Database(),4); }
S2_TEST(UpstreamHealWoundRefreshHealthyCriticals, Database()) { HealWoundRefresh(t.Database(),5); }
S2_TEST(UpstreamHealthSurvivalThreshold, Database()) { HealthSurvivalThreshold(t.Database()); }
S2_TEST(UpstreamEmptyCriticalApplication, Database()) { EmptyCriticalApplication(t.Database()); }
S2_TEST(UpstreamIdleBlocker, Game().InGameDirectory().Timeout(60)) { IdlePathBlocker(t.Database(), t.Resources()); }
S2_TEST(UpstreamHiddenPortrait) { HiddenPortraitAck(); }
S2_TEST(UpstreamClueInitialization) { ClueInitialization(); }
S2_TEST(UpstreamStoreDrop) { StoreDropPosition(); }
S2_TEST(UpstreamInventoryActor) { InventoryTransferActor(true); }
S2_TEST(UpstreamSlotActor) { InventoryTransferActor(false); }
S2_TEST(UpstreamOwnerlessInventoryDrag) { OwnerlessInventoryDrag(); }
S2_TEST(UpstreamGeometryHash) { GeometryHashBuckets(); }
S2_TEST(UpstreamClueNotification, Game().InGameDirectory().Timeout(60)) { ImmediateClueNotification(t.Database(), t.Resources()); }
S2_TEST(UpstreamCluepickup, Game().InGameDirectory().Timeout(60)) { ImmediateCluePickup(t.Database(), t.Resources(), false); }
S2_TEST(UpstreamCluecapacity, Game().InGameDirectory().Timeout(60)) { ImmediateCluePickup(t.Database(), t.Resources(), true); }
S2_TEST(UpstreamDeadPilot, Game().InGameDirectory().Timeout(60)) { PKShellWorld(t.Database(), t.Resources(), true); }
S2_TEST(UpstreamPKWaypoint, Game().InGameDirectory().Timeout(60)) { PKShellWorld(t.Database(), t.Resources(), false); }
S2_TEST(UpstreamPKCriticalFeedback, Game().InGameDirectory().Timeout(60)) { PKShellWorld(t.Database(), t.Resources(), false, false, 1); }
S2_TEST(UpstreamPKPoseFeedback, Game().InGameDirectory().Timeout(60)) { PKShellWorld(t.Database(), t.Resources(), false, false, 2); }
S2_TEST(UpstreamHumanSequenceHiding, Game().InGameDirectory().Timeout(60)) { HiddenUnitTint(t.Database(), t.Resources(), true); }
S2_TEST(UpstreamPKSequenceHiding, Game().InGameDirectory().Timeout(60)) { PKShellWorld(t.Database(), t.Resources(), false, false, 5); }
S2_TEST(UpstreamHiddenPKMaterial, Game().InGameDirectory().Timeout(60)) { PKShellWorld(t.Database(), t.Resources(), false, false, 4); }
S2_TEST(UpstreamPKTurnAnimation, Game().InGameDirectory().Timeout(60)) { PKShellWorld(t.Database(), t.Resources(), false, false, 3); }
S2_TEST(UpstreamPKModelOwnership, Game().InGameDirectory().Timeout(60)) { PKShellWorld(t.Database(), t.Resources(), false, true); }
}
