.intel_syntax noprefix
.text
# Offsets in plugin.cpp State
.equ ENABLED, 8
.equ READY, 9
.equ PENDING, 10
.equ RETRYLOG, 15
.equ MASKLOG, 96
.equ CONTROLLER, 16
.equ PROFILE, 24
.equ MENU, 72
.equ BUTTON, 80
.equ WIDGET, 88
.macro native target
 mov r11,[rip+storage]
 call [r11+\target]
.endm
.macro resumeAt target, delta=0
 mov r11,[rip+storage]
 mov r11,[r11+\target]
 lea r11,[r11+\delta]
 jmp r11
.endm
# RBX is the active widget after BP_OnActivated.
menuActive:
 mov rcx,rbx
 call collapseButton
 lea rcx,[rbx+0x410]
 native addrBroadcast
 lea rcx,[rbx+0x3c0]
 resumeAt addrMenu,19

# UWidget::execSetVisibility. Never dereference a cached UObject.
# Only override the live argument if both its address and name match.
visibility:
 movzx edx,byte ptr [rsp+0x30]
 mov r10,[rip+storage]
 cmp [r10+WIDGET],rdi
 jne passThrough
 mov rax,[rdi+24]
 cmp rax,[r10+BUTTON]
 jne passThrough
 mov edx,1
passThrough:
 mov rax,[rbx+0x20]
 xor ecx,ecx
 test rax,rax
 setne cl
 resumeAt addrVisibility,17

# Start the original timer even for previously shown rewards if we need it.
# If player synchronization has not happened yet, allow the timer to start.
schedule:
 mov r10,[rip+storage]
 cmp byte ptr [r10+ENABLED],0
 je skipSchedule
 cmp [r10+PROFILE],rax
 jne registerTimer
 cmp byte ptr [r10+PENDING],0
 je skipSchedule
registerTimer:
 lea rdx,[rbp-0x29]
 resumeAt addrSchedule,17
skipSchedule:
 resumeAt addrTimerEnd

outgoing:
 mov r10,[rip+storage]
 mov [r10+CONTROLLER],rdi
 mov rcx,r14
 call updateProfile
 mov r10,[rip+storage]
 cmp byte ptr [r10+ENABLED],0
 jne originalFlag
 cmp byte ptr [r14+0xd0],0
 je clearFlag
 cmp byte ptr [r10+MASKLOG],1
 je clearFlag
 mov byte ptr [r10+MASKLOG],1
 lea rcx,[rip+masked]
 call info
clearFlag:
 xor eax,eax
 jmp sendList
originalFlag:
 movzx eax,byte ptr [r14+0xd0]
sendList:
 lea rdx,[r14+0xd8]
 resumeAt addrSend,15

# Filter local session entries before the player merges them into the profile.
merging:
 mov r10,[rip+storage]
 cmp rbp,[r10+CONTROLLER]
 jne mergeOriginal
 cmp r13,[r10+PROFILE]
 jne mergeOriginal
 cmp byte ptr [r10+READY],1
 jne mergeOriginal
 cmp byte ptr [r10+ENABLED],0
 jne mergeList
 lea rcx,[rbp+0x980]
 call filterOutfit
mergeList:
 lea rcx,[rbp+0x970]
 call editArray
 test eax,eax
 jle mergeOriginal
 mov r10,[rip+storage]
 cmp byte ptr [r10+ENABLED],0
 jne mergeOriginal
 lea rcx,[rip+filteredMerge]
 call info
mergeOriginal:
 mov rbx,[rbp+0x970]
 movsxd rsi,dword ptr [rbp+0x978]
 shl rsi,4
 resumeAt addrMerge,18

# Filter the local live component before the game reads its array view.
component:
 mov r10,[rip+storage]
 cmp r14,[r10+CONTROLLER]
 jne originalView
 cmp byte ptr [r10+READY],1
 jne originalView
 cmp byte ptr [r10+ENABLED],0
 jne originalView
 sub rsp,48
 mov [rsp+32],rax
 lea rcx,[rax+0xd8]
 call editArray
 test eax,eax
 jle viewDone
 lea rcx,[rip+filteredView]
 call info
viewDone:
 mov rax,[rsp+32]
 add rsp,48
originalView:
 lea rdx,[rsp+0x40]
 mov rcx,rax
 native addrView
 mov rbx,[rsp+0x40]
 resumeAt addrComponent,18

# This call site is after the valid local player and profile checks.
# Only a pending addition can request the popup. Do not write the shown flag.
notify:
 mov r10,[rip+storage]
 cmp rax,[r10+PROFILE]
 jne noNotice
 cmp byte ptr [r10+PENDING],1
 jne noNotice
 mov rcx,rbx
 movzx edx,sil
 call quest
 test al,al
 jz noNotice
 mov r10,[rip+storage]
 mov byte ptr [r10+PENDING],2
 mov rcx,rdi
 native addrEvent
 test al,al
 jz retry
 mov r10,[rip+storage]
 mov byte ptr [r10+PENDING],0
 lea rcx,[rip+shown]
 call info
 mov rcx,rdi
 resumeAt addrNotify,57
retry:
 mov r10,[rip+storage]
 mov byte ptr [r10+PENDING],1
 cmp byte ptr [r10+RETRYLOG],1
 je noNotice
 mov byte ptr [r10+RETRYLOG],1
 lea rcx,[rip+deferred]
 call info
noNotice:
 resumeAt addrNoticeEnd

# Reproduce the native stack frame, enter just the quest check with
# the notification history register clear, and retain the quest override.
quest:
 mov [rsp+8],rbx
 push rbp
 push rsi
 push rdi
 sub rsp,64
 movzx ebp,dl
 xor esi,esi
 mov rdi,rcx
 resumeAt addrQuest,57

# R15 is the world save. Filter before restoration iterates the active names.
loadLayers:
 lea rcx,[r15+0x488]
 lea rdx,[rip+layerLoad]
 call filterLayers
 movsxd rcx,dword ptr [r15+0x490]
 mov [rsp+0x130],rsi
 resumeAt addrLoad,15

# R14 is the outgoing world save. Run after the extra active layer merge.
saveLayers:
 lea rcx,[r14+0x488]
 lea rdx,[rip+layerSave]
 call filterLayers
 mov rcx,r12
 native addrInstance
 mov rcx,rax
 native addrSession
 resumeAt addrSave,16

masked: .asciz "Masked bMGR for world sync. Profile flag unchanged."
filteredMerge: .asciz "Removed Blueberry entries from controller merge."
filteredView: .asciz "Removed Blueberry entries from live component."
layerLoad: .asciz "ActiveDataLayers (load)"
layerSave: .asciz "ActiveDataLayers (save)"
shown: .asciz "Blueberry notification event returned true."
deferred: .asciz "Notification deferred until the next eligible check."
.balign 8
storage: .quad state
.data
.global state
state: .zero 6400
