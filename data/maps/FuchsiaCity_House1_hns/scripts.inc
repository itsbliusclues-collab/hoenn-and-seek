FuchsiaCity_House1_hns_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, HoennSeek_EventScript_KogaStudyOnLoad @ 2.3 K7: the stairs behind the cabinet
	.byte 0

FuchsiaCity_House1_EventScript_BillsOlderSister::
	msgbox FuchsiaCity_House1_Text_BillsOlderSister, MSGBOX_NPC
	end

FuchsiaCity_House1_EventScript_Youngster::
	msgbox FuchsiaCity_House1_Text_Youngster, MSGBOX_NPC
	end

FuchsiaCity_House1_Text_BillsOlderSister:
	.string "My grandpa is at my brother BILL's\n"
	.string "on CERULEAN CAPE.$"

FuchsiaCity_House1_Text_Youngster:
	.string "I saw these weird, slow POKéMON on\n"
	.string "CYCLING ROAD.$"

