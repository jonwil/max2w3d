/*
**	Command & Conquer Generals Zero Hour(tm)
**	Copyright 2025 Electronic Arts Inc.
**
**	This program is free software: you can redistribute it and/or modify
**	it under the terms of the GNU General Public License as published by
**	the Free Software Foundation, either version 3 of the License, or
**	(at your option) any later version.
**
**	This program is distributed in the hope that it will be useful,
**	but WITHOUT ANY WARRANTY; without even the implied warranty of
**	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
**	GNU General Public License for more details.
**
**	You should have received a copy of the GNU General Public License
**	along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/

/////////////////////////////////////////////////////////////////////////EA-V1
// $File: //depot/GeneralsMD/Staging/code/Libraries/Source/debug/debug_except.cpp $
// $Author: mhoffe $
// $Revision: #1 $
// $DateTime: 2003/07/03 11:55:26 $
//
// ©2003 Electronic Arts
//
// Unhandled exception handler
//////////////////////////////////////////////////////////////////////////////
#include "_pch.h"
#include <commctrl.h>
#include <malloc.h>
#include <float.h>
#include <tlhelp32.h>

#pragma comment (lib,"comctl32")

DebugExceptionhandler::EmbeddedDumpData* DebugExceptionhandler::s_EmbeddedDumpData = 0;
unsigned DebugExceptionhandler::s_EmbeddedDumpDataSize = 0;
using namespace DebugNamespace;

void CopyTextToClipboard(const char *msg)
{
  if (msg && OpenClipboard(0))
  {
    HGLOBAL hMem = GlobalAlloc(GMEM_DDESHARE | GHND, strlen(msg) + 1);

    if (hMem)
    {
      char *pMem = (char *)GlobalLock(hMem);
      strcpy(pMem, msg);
      GlobalUnlock(hMem);
      EmptyClipboard();
      SetClipboardData(CF_TEXT, hMem);
    }

    CloseClipboard();
  }
}

DebugExceptionhandler::DebugExceptionhandler(void)
{
  // don't do anything here!
}

const char *DebugExceptionhandler::GetExceptionType(struct _EXCEPTION_POINTERS *exptr, char *explanation)
{
  #define EX(code,text)   \
    case EXCEPTION_##code: strcpy(explanation,text); return "EXCEPTION_" #code;

  switch(exptr->ExceptionRecord->ExceptionCode)
  {
		case EXCEPTION_ACCESS_VIOLATION:
      wsprintf(explanation,
             "The thread tried to read from or write to a virtual\n"
             "address for which it does not have the appropriate access.\n"
             "Access address 0x%08x was %s.",
                exptr->ExceptionRecord->ExceptionInformation[1],
                exptr->ExceptionRecord->ExceptionInformation[0]?"written to":"read from");
      return "EXCEPTION_ACCESS_VIOLATION";
		EX(ARRAY_BOUNDS_EXCEEDED,"The thread tried to access an array element that\n"
                             "is out of bounds and the underlying hardware\n"
                             "supports bounds checking.")
		EX(BREAKPOINT,"A breakpoint was encountered.")
		EX(DATATYPE_MISALIGNMENT,"The thread tried to read or write data that is\n"
                             "misaligned on hardware that does not provide alignment.\n"
                             "For example, 16-bit values must be aligned on\n"
                             "2-byte boundaries; 32-bit values on 4-byte\n"
                             "boundaries, and so on.")
		EX(FLT_DENORMAL_OPERAND,"One of the operands in a floating-point operation is\n"
                            "denormal. A denormal value is one that is too small\n"
                            "to represent as a standard floating-point value.")
		EX(FLT_DIVIDE_BY_ZERO,"The thread tried to divide a floating-point\n"
                          "value by a floating-point divisor of zero.")
		EX(FLT_INEXACT_RESULT,"The result of a floating-point operation\n"
                          "cannot be represented exactly as a decimal fraction.")
		EX(FLT_INVALID_OPERATION,"Some strange unknown floating point operation was attempted.")
		EX(FLT_OVERFLOW,"The exponent of a floating-point operation is greater\n"
                    "than the magnitude allowed by the corresponding type.")
		EX(FLT_STACK_CHECK,"The stack overflowed or underflowed as the result\n"
                       "of a floating-point operation.")
		EX(FLT_UNDERFLOW,"The exponent of a floating-point operation is less\n"
                     "than the magnitude allowed by the corresponding type.")
    EX(GUARD_PAGE,"A guard page was accessed.")
		EX(ILLEGAL_INSTRUCTION,"The thread tried to execute an invalid instruction.")
		EX(IN_PAGE_ERROR,"The thread tried to access a page that was not\n"
                     "present, and the system was unable to load the page.\n"
                     "For example, this exception might occur if a network "
                     "connection is lost while running a program over the network.")
		EX(INT_DIVIDE_BY_ZERO,"The thread tried to divide an integer value by\n"
                          "an integer divisor of zero.")
		EX(INT_OVERFLOW,"The result of an integer operation caused a carry\n"
                    "out of the most significant bit of the result.")
		EX(INVALID_DISPOSITION,"An exception handler returned an invalid disposition\n"
                           "to the exception dispatcher. Programmers using a\n"
                           "high-level language such as C should never encounter\n"
                           "this exception.")
    EX(INVALID_HANDLE,"An invalid Windows handle was used.")
		EX(NONCONTINUABLE_EXCEPTION,"The thread tried to continue execution after\n"
                                "a noncontinuable exception occurred.")
		EX(PRIV_INSTRUCTION,"The thread tried to execute an instruction whose\n"
                        "operation is not allowed in the current machine mode.")
		EX(SINGLE_STEP,"A trace trap or other single-instruction mechanism\n"
                   "signaled that one instruction has been executed.")
		EX(STACK_OVERFLOW,"The thread used up its stack.")
    case 0xE06D7363: strcpy(explanation,"Microsoft C++ Exception"); return "EXCEPTION_MS";
    default:
      wsprintf(explanation,"Unknown exception code 0x%08x",exptr->ExceptionRecord->ExceptionCode);
      return "EXCEPTION_UNKNOWN";
  }

  #undef EX
}

void DebugExceptionhandler::LogExceptionLocation(Debug &dbg, struct _EXCEPTION_POINTERS *exptr)
{
  struct _CONTEXT &ctx=*exptr->ContextRecord;

  char buf[512];
  DebugStackwalk::Signature::GetSymbol(ctx.Eip,buf,sizeof(buf));
  dbg << "Exception occured at\n" << buf << ".";
}

void DebugExceptionhandler::LogRegisters(Debug &dbg, struct _EXCEPTION_POINTERS *exptr)
{
  struct _CONTEXT &ctx=*exptr->ContextRecord;

  dbg << Debug::FillChar('0')
      << Debug::Hex()
      <<  "EAX:" << Debug::Width(8) << ctx.Eax 
      << " EBX:" << Debug::Width(8) << ctx.Ebx
      << " ECX:" << Debug::Width(8) << ctx.Ecx << "\n"
      <<  "EDX:" << Debug::Width(8) << ctx.Edx 
      << " ESI:" << Debug::Width(8) << ctx.Esi
      << " EDI:" << Debug::Width(8) << ctx.Edi << "\n"
      <<  "EIP:" << Debug::Width(8) << ctx.Eip 
      << " ESP:" << Debug::Width(8) << ctx.Esp
      << " EBP:" << Debug::Width(8) << ctx.Ebp << "\n"
      <<  "Flags:" << Debug::Bin() << Debug::Width(32) << ctx.EFlags << Debug::Hex() << "\n"
      <<  "CS:" << Debug::Width(4) << ctx.SegCs
      << " DS:" << Debug::Width(4) << ctx.SegDs
      << " SS:" << Debug::Width(4) << ctx.SegSs
      << "\nES:" << Debug::Width(4) << ctx.SegEs
      << " FS:" << Debug::Width(4) << ctx.SegFs
      << " GS:" << Debug::Width(4) << ctx.SegGs << "\n" << Debug::FillChar() << Debug::Dec();
}

void DebugExceptionhandler::LogFPURegisters(Debug &dbg, struct _EXCEPTION_POINTERS *exptr)
{
  struct _CONTEXT &ctx=*exptr->ContextRecord;

  if (!(ctx.ContextFlags&CONTEXT_FLOATING_POINT))
  {
    dbg << "FP registers not available\n";
    return;
  }

  FLOATING_SAVE_AREA &flt=ctx.FloatSave;
  dbg << Debug::Bin() << Debug::FillChar('0')
      << "CW:" << Debug::Width(16) << (flt.ControlWord&0xffff) << "\n"
      << "SW:" << Debug::Width(16) << (flt.StatusWord&0xffff) << "\n"
      << "TW:" << Debug::Width(16) << (flt.TagWord&0xffff) << "\n"
      << Debug::Hex() 
      << "ErrOfs:      " << Debug::Width(8) << flt.ErrorOffset
      << " ErrSel:  "    << Debug::Width(8) << flt.ErrorSelector << "\n"
      << "DataOfs:     " << Debug::Width(8) << flt.DataOffset
      << " DataSel: "    << Debug::Width(8) << flt.DataSelector << "\n"
      << "Cr0NpxState: " << Debug::Width(8) << flt.Cr0NpxState << "\n";

  for (unsigned k=0;k<SIZE_OF_80387_REGISTERS/10;++k)
  {
    dbg << Debug::Dec() << "ST(" << k << ") ";
    dbg.SetPrefixAndRadix("",16);

    BYTE *value=flt.RegisterArea+k*10;
    for (unsigned i=0;i<10;i++)
      dbg << Debug::Width(2) << value[i];

    double fpVal;

    // convert from temporary real (10 byte) to double
    _asm
    {
      mov eax,value
      fld tbyte ptr [eax]
      fstp qword ptr [fpVal]
    }

    dbg << " " << fpVal << "\n";
  }
  dbg << Debug::FillChar() << Debug::Dec();
}

// include exception dialog box
#include "rc_exception.inl"

// stupid dialog box function needs this
static struct _EXCEPTION_POINTERS *exPtrs;

static char *s_exceptionMessage;

// and this saves us from re-generating register/version info again...
static char regInfo[1024],verInfo[256];

// and this saves us from doing a stack walk twice
static DebugStackwalk::Signature sig;

static BOOL CALLBACK ExceptionDlgProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
  switch(uMsg)
  {
    case WM_INITDIALOG:
      break;
    case WM_COMMAND:
      if (LOWORD(wParam)==IDOK || LOWORD(wParam)==4)
        EndDialog(hWnd,LOWORD(wParam));
      else if (LOWORD(wParam) == IDHELP)
        CopyTextToClipboard(s_exceptionMessage);
    default:
      return FALSE;
  }

  // init dialog box
  HMODULE kernel = LoadLibrary("kernel32");

  if (kernel)
  {
    long (__stdcall * _IsDebuggerPresent)(void)=(long(__stdcall *)(void))GetProcAddress(kernel,"IsDebuggerPresent");

    if (_IsDebuggerPresent && _IsDebuggerPresent() == 0)
    {
      ShowWindow(GetDlgItem(hWnd, 4), SW_HIDE);
    }
  }

  // version
  SendDlgItemMessage(hWnd,103,WM_SETTEXT,0,(LPARAM)verInfo);

  // registers
  char *p=regInfo;
  for (char *q=p;;q++)
  {
    if (!*q||*q=='\n')
    {
      bool quit=!*q; *q=0;
      SendDlgItemMessage(hWnd,105,LB_ADDSTRING,0,(LPARAM)p);
      if (quit)
        break;
      p=q+1;
    }
    else if (*q=='\r')
    {
      *q=0;
    }
  }

  // yes, this generates a GDI leak but we're crashing anyway
  SendDlgItemMessage(hWnd,105,WM_SETFONT,(WPARAM)CreateFont(13,0,0,0,FW_NORMAL,
                FALSE,FALSE,FALSE,ANSI_CHARSET,
                OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,
                DEFAULT_QUALITY,FIXED_PITCH|FF_MODERN,NULL),MAKELPARAM(TRUE,0));

  // exception type
  SendDlgItemMessage(hWnd,100,WM_SETTEXT,0,(LPARAM)
            DebugExceptionhandler::GetExceptionType(exPtrs,regInfo));
  SendDlgItemMessage(hWnd,101,WM_SETTEXT,0,(LPARAM)regInfo);

  // address
  struct _CONTEXT &ctx=*exPtrs->ContextRecord;
  DebugStackwalk::Signature::GetSymbol(ctx.Eip,regInfo,sizeof(regInfo));
  SendDlgItemMessage(hWnd,102,WM_SETTEXT,0,(LPARAM)regInfo);

  // stack 
  // (this code is a little messy because we're dealing with a raw list control)
  HWND list;
  list=GetDlgItem(hWnd,104);
  if (!sig.Size())
  {
    LVCOLUMN c;
    c.mask=LVCF_TEXT|LVCF_WIDTH;
    c.pszText="";
    c.cx=690;
    ListView_InsertColumn(list,0,&c);

    LVITEM item;
    item.iItem=0;
    item.iSubItem=0;
    item.mask=LVIF_TEXT;
    item.pszText="No stack data available - check for dbghelp.dll";

    item.iItem=ListView_InsertItem(list,&item);
  }
  else
  {
    // add columns first
    LVCOLUMN c;
    c.mask=LVCF_TEXT|LVCF_WIDTH;
    c.pszText="";
    c.cx=0; // first column is empty (can't right-align 1st column)
    ListView_InsertColumn(list,0,&c);

    c.mask=LVCF_TEXT|LVCF_WIDTH|LVCF_FMT;
    c.pszText="Address";
    c.cx=60;
    c.fmt=LVCFMT_RIGHT;
    ListView_InsertColumn(list,1,&c);

    c.mask=LVCF_TEXT|LVCF_WIDTH;
    c.pszText="Module";
    c.cx=120;
    ListView_InsertColumn(list,2,&c);

    c.pszText="Symbol";
    c.cx=300;
    ListView_InsertColumn(list,3,&c);

    c.pszText="File";
    c.cx=130;
    ListView_InsertColumn(list,4,&c);

    c.pszText="Line";
    c.cx=80;
    ListView_InsertColumn(list,5,&c);

    // now add stack walk lines
    for (unsigned k=0;k<sig.Size();k++)
    {
      DebugStackwalk::Signature::GetSymbol(sig.GetAddress(k),regInfo,sizeof(regInfo));
      
      LVITEM item;
      item.iItem=k;
      item.iSubItem=0;
      item.mask=0;
      item.iItem=ListView_InsertItem(list,&item);
      item.mask=LVIF_TEXT;

      item.iSubItem++;
      item.pszText=strtok(regInfo," ");
      ListView_SetItem(list,&item);

      item.iSubItem++;
      item.pszText=strtok(NULL,",");
      ListView_SetItem(list,&item);

      item.iSubItem++;
      item.pszText=strtok(NULL,",");
      ListView_SetItem(list,&item);

      item.iSubItem++;
      item.pszText=strtok(NULL,":");
      ListView_SetItem(list,&item);
      
      item.iSubItem++;
      item.pszText=strtok(NULL,"");
      ListView_SetItem(list,&item);
    }
  }

  return TRUE;
}

static BOOL __stdcall EnumThreadWndProc(HWND hwnd, LPARAM lParam)
{
  *(HWND *)lParam=hwnd;
  return false;
}

#include <stdio.h>

char cmdLineHelper[512];

LONG __stdcall DebugExceptionhandler::ExceptionFilter(struct _EXCEPTION_POINTERS* pExPtrs)
{
  // we should not be calling ourselves! 
  static bool inExceptionFilter;
  if (inExceptionFilter)
  {
    MessageBox(NULL,"Exception in exception handler","Fatal error",MB_OK);
    return EXCEPTION_CONTINUE_SEARCH;
  }
  inExceptionFilter=true;

  if (pExPtrs->ExceptionRecord->ExceptionCode==EXCEPTION_STACK_OVERFLOW)
  {
    // almost everything we are about to do will generate a second
    // stack overflow... double fault... so give at least a little warning
    OutputDebugString("EA/DEBUG: EXCEPTION_STACK_OVERFLOW\n");
  }

  // Let's log some info
  Debug &dbg=*Debug::InstancePtr;
  bool isInFatalCrashDialog = (pExPtrs->ExceptionRecord->ExceptionCode == EXCEPTION_HANDLE_OUR_CRASH_DIALOG);
  dbg.m_stackWalk.StackWalk(sig,pExPtrs->ContextRecord,true); 

  int sizeEmbeddedData = 2 * sizeof(unsigned);
  unsigned a;

  for (a = 0; a < s_EmbeddedDumpDataSize; a++)
  {
    sizeEmbeddedData += s_EmbeddedDumpData[a].m_DataSize + 2 * sizeof(unsigned);
  }

  volatile char* dumpEmbeddedData = (char*)_alloca(sizeEmbeddedData);
  if (dumpEmbeddedData)
  {
    char* p = (char*)dumpEmbeddedData;

    *(unsigned*)p = '____';
    p += sizeof(unsigned);

    for (a = 0; a < s_EmbeddedDumpDataSize; a++)
    {
      *(unsigned*)p = s_EmbeddedDumpData[a].m_UniqueID;
      p += sizeof(unsigned);

      memcpy(p, s_EmbeddedDumpData[a].m_Data, s_EmbeddedDumpData[a].m_DataSize);
      p += s_EmbeddedDumpData[a].m_DataSize;

      *(unsigned*)p = '----';
      p += sizeof(unsigned);
    }

    *(unsigned*)p = '____';
    p += sizeof(unsigned);
  }

  DebugWriteMiniDump(pExPtrs,dbg.m_fullMemoryDump);

  char exeName[512];
  GetModuleFileName(0, exeName, sizeof(exeName));
  wsprintf(cmdLineHelper, "crashmailer.exe %i %s", GetCurrentProcessId(), exeName);
  STARTUPINFO suInfo;
  memset(&suInfo, 0, sizeof(suInfo));
  suInfo.cb = sizeof(suInfo);
  PROCESS_INFORMATION procInfo;
  CreateProcess(0, cmdLineHelper, 0, 0, false, NORMAL_PRIORITY_CLASS, 0, 0, &suInfo, &procInfo);

  // we're logging an exception
  InterlockedIncrement((LONG *)&dbg.disableAssertsEtc);
  if (dbg.curType!=DebugIOInterface::StringType::MAX)
    dbg.FlushOutput();
  dbg.StartOutput(DebugIOInterface::StringType::Exception,"");

  // start off with the exception type & location
  dbg << "\n" << Debug::RepeatChar('=',80) << "\n";
  dbg << GetExceptionType(pExPtrs,regInfo) << ":\n" << regInfo << "\n\n";
  LogExceptionLocation(dbg,pExPtrs); dbg << "\n\n";

  // build info must be saved off for dialog...
  unsigned curOfs=dbg.ioBuffer[DebugIOInterface::Exception].used;
  dbg.WriteBuildInfo(); 
  unsigned len=dbg.ioBuffer[DebugIOInterface::Exception].used-curOfs;
  if (len>=sizeof(verInfo))
    len=sizeof(verInfo)-1;
  memcpy(verInfo,dbg.ioBuffer[DebugIOInterface::Exception].buffer+curOfs,len);
  verInfo[len]=0;
  dbg << "\n\n";

  // save off register info as well...
  curOfs=dbg.ioBuffer[DebugIOInterface::Exception].used;
  LogRegisters(dbg,pExPtrs); dbg << "\n";

  static unsigned fpuCW;

  _asm
  {
    fnclex
  };

  _control87(MCW_EM,MCW_EM);

  LogFPURegisters(dbg,pExPtrs); dbg << "\n";

  len=dbg.ioBuffer[DebugIOInterface::Exception].used-curOfs;
  if (len>=sizeof(regInfo))
    len=sizeof(regInfo)-1;
  memcpy(regInfo,dbg.ioBuffer[DebugIOInterface::Exception].buffer+curOfs,len);
  regInfo[len]=0;

  dbg << sig << "\n";

  dbg << "Bytes around EIP:" << Debug::MemDump::Char(((char *)(pExPtrs->ContextRecord->Eip))-32,80);

  const char *exceptionMessage = dbg.GetIOBuffer( DebugIOInterface::Exception );
  if( exceptionMessage )
  {
    s_exceptionMessage = (char *)DebugReAllocMemory( s_exceptionMessage, strlen(exceptionMessage) );
    if( s_exceptionMessage )
    {
      strcpy( s_exceptionMessage, exceptionMessage );
    }
  }

  dbg.FlushOutput();
  dbg.FlushIO();
  HWND appHWnd = 0;
  EnumThreadWindows(GetCurrentThreadId(), EnumThreadWndProc, (LPARAM)&appHWnd);

  if (appHWnd)
  {
    ShowWindow(appHWnd, SW_MINIMIZE);
  }

  if (!isInFatalCrashDialog)
  {
    // Show a dialog box
    InitCommonControls();
    exPtrs=pExPtrs;
    dbg.m_displayingDialog = true;

    if (DialogBoxIndirect(NULL,(LPDLGTEMPLATE)rcException,NULL,ExceptionDlgProc) == 4)
    {
      dbg.m_displayingDialog = false;
      inExceptionFilter = false;
      _asm int 0x03;
    }

    dbg.m_displayingDialog = false;
  }

  inExceptionFilter = false;
  ExitProcess(666);
  return EXCEPTION_EXECUTE_HANDLER;
}

static const char *title;
static const char *msg;

void CopyAssertTextToClipboard()
{
  int len = 0;

  if (*title)
  {
    len = strlen(title) + 2;
  }

  if (*msg)
  {
    len += strlen(msg) + 2;
  }

  if (*Debug::GetVersionString())
  {
    len += strlen(Debug::GetVersionString()) + 2;
  }

  if (*Debug::GetInternalVersionString())
  {
    len += strlen(Debug::GetInternalVersionString()) + 2;
  }

  if (*Debug::GetDateString())
  {
    len += strlen(Debug::GetDateString()) + 2;
  }

  char *messageText = (char *)DebugAllocMemory(len + 1);

  if (messageText)
  {
    *messageText = 0;

    if (*title)
    {
      strcat(messageText, title);
      strcat(messageText, "\r\n");
    }

    if (*msg)
    {
      strcat(messageText, msg);
      strcat(messageText, "\r\n");
    }

    if (*Debug::GetVersionString())
    {
      strcat(messageText, Debug::GetVersionString());
      strcat(messageText, "\r\n");
    }

    if (*Debug::GetInternalVersionString())
    {
      strcat(messageText, Debug::GetInternalVersionString());
      strcat(messageText, "\r\n");
    }

    if (*Debug::GetDateString())
    {
      strcat(messageText, Debug::GetDateString());
      strcat(messageText, "\r\n");
    }

    CopyTextToClipboard(messageText);
    DebugFreeMemory(messageText);
  }
  else
  {
    CopyTextToClipboard(msg);
  }
}

static BOOL CALLBACK AssertDlgProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
  switch (uMsg)
  {
  case WM_INITDIALOG:
    if (!DebugIsDebuggerPresent())
    {
      ShowWindow(GetDlgItem(hWnd, 4), SW_HIDE);
    }

    SetWindowText(hWnd, title);
    SendDlgItemMessage(hWnd, 100, WM_SETTEXT, 0, (LPARAM)msg);
    return 1;

  case WM_COMMAND:
    {
      if (LOWORD(wParam) == 1 || LOWORD(wParam) == 3 || LOWORD(wParam) == 5 || LOWORD(wParam) == 7)
        EndDialog(hWnd, LOWORD(wParam));
      else if (LOWORD(wParam) == 2)
        EndDialog(hWnd, 1);
      else if (LOWORD(wParam) == 4)
        EndDialog(hWnd, 2);
      else if (LOWORD(wParam) == 9)
        CopyAssertTextToClipboard();
    }
  }

  return 0;
}

namespace
{
  struct AssertingThreadData
  {
    DWORD assertingProcessID;
    DWORD assertingThreadID;
    HANDLE (WINAPI *openThreadFunc)(DWORD, BOOL, DWORD);
    HANDLE hSnapshot;
  };

  int s_activeAssertionID;
  bool s_mainThreadIsAlreadyDone;
  int s_mainThreadHeartbeatTime;

  void UnsuspendAllThreads(HANDLE (WINAPI *OpenThreadFunc)(DWORD, BOOL, DWORD), HANDLE hSnapshot, DWORD processID, DWORD threadID)
  {
    THREADENTRY32 te;
    te.dwSize = sizeof(te);

    if (Thread32First(hSnapshot, &te))
    {
      do
      {
        if (te.th32OwnerProcessID == processID && te.th32ThreadID != threadID)
        {
          HANDLE hThread = OpenThreadFunc(THREAD_SUSPEND_RESUME, FALSE, te.th32ThreadID);
          ResumeThread(hThread);
          CloseHandle(hThread);
        }
      } while (Thread32Next(hSnapshot, &te));
    }
  }

  unsigned long __stdcall UnlockThreadsIfDeadlockedThreadEntry(void *lpParameter)
  {
    AssertingThreadData *assertData;
    int assertCallingMe;
    int runningTime;
    const int TIME_TO_DECIDE_THERE_IS_A_PROBLEM = 3;
    Sleep(3000);
    runningTime = TIME_TO_DECIDE_THERE_IS_A_PROBLEM;
    assertCallingMe = s_activeAssertionID;

    while (!s_mainThreadIsAlreadyDone && runningTime - s_mainThreadHeartbeatTime < TIME_TO_DECIDE_THERE_IS_A_PROBLEM)
    {
      Sleep(1000);
      runningTime++;
    }

    if (s_mainThreadIsAlreadyDone || assertCallingMe != s_activeAssertionID)
    {
      return 0;
    }

    assertData = (AssertingThreadData *)lpParameter;
    UnsuspendAllThreads(assertData->openThreadFunc, assertData->hSnapshot, assertData->assertingProcessID, assertData->assertingThreadID);
    return 1;
  }

  void __stdcall UpdateHeartbeatProc(HWND hWnd, UINT nMsg, UINT_PTR nIDEvent, DWORD dwTime)
  {
    s_mainThreadHeartbeatTime++;
  }
}

#include "rc_assert.inl"

DebugShow DebugShowAssert(const char *title, const char *msg)
{
  HMODULE kernel = LoadLibrary("kernel32");
  HANDLE (WINAPI *_OpenThread)(DWORD, BOOL, DWORD) = (HANDLE (WINAPI *)(DWORD, BOOL, DWORD))GetProcAddress(kernel, "OpenThread");
  HANDLE hSnap = CreateToolhelp32Snapshot(TH32CS_SNAPTHREAD, 0);
  THREADENTRY32 te;
  te.dwSize = sizeof(te);
  DWORD pid = GetCurrentProcessId();
  DWORD tid = GetCurrentThreadId();

  if (_OpenThread && Thread32First(hSnap, &te))
  {
    do
    {
      if (te.th32OwnerProcessID == pid && te.th32ThreadID != tid)
      {
        HANDLE hThread = _OpenThread(THREAD_SUSPEND_RESUME, FALSE, te.th32ThreadID);
        SuspendThread(hThread);
        CloseHandle(hThread);
      }
    } while (Thread32Next(hSnap, &te));
  }

  s_mainThreadHeartbeatTime = 0;
  s_mainThreadIsAlreadyDone = false;
  s_activeAssertionID++;
  AssertingThreadData unlockData;
  unlockData.assertingProcessID = pid;
  unlockData.assertingThreadID = tid;
  unlockData.hSnapshot = hSnap;
  unlockData.openThreadFunc = _OpenThread;
  DWORD unlockThreadID;
  HANDLE unlockThreadHandle = CreateThread(0, 0, UnlockThreadsIfDeadlockedThreadEntry, &unlockData, 0, &unlockThreadID);
  int heartbeatTimer = SetTimer(0, 0, 1000, UpdateHeartbeatProc);
  LeaveCriticalSection(&g_CritSect);
  ::title = title;
  ::msg = msg;
  DebugShow res = (DebugShow)DialogBoxIndirect(0, (LPDLGTEMPLATE)rcAssert, 0, AssertDlgProc);
  bool emergencyUnlockThreadAlreadyDidItsThing = false;
  DWORD threadReturn;

  if (GetExitCodeThread(unlockThreadHandle, &threadReturn) && threadReturn == 1)
    emergencyUnlockThreadAlreadyDidItsThing = true;

  s_mainThreadIsAlreadyDone = true;

  if (heartbeatTimer != 0)
    KillTimer(0, heartbeatTimer);

  EnterCriticalSection(&g_CritSect);

  if (_OpenThread && !emergencyUnlockThreadAlreadyDidItsThing)
    UnsuspendAllThreads(_OpenThread, hSnap, pid, tid);

  CloseHandle(hSnap);
  return res;
}

static void (*oldRaise)(DWORD, DWORD, DWORD, const DWORD *);

static void __stdcall MyRaiseException(DWORD dwExceptionCode, DWORD dwExceptionFlags, DWORD nNumberOfArguments, const DWORD *lpArguments)
{
  if (Debug::IsWindowed())
  {
    EXCEPTION_RECORD er;
    memset(&er,0,sizeof(er));
    er.ExceptionCode=0xE06D7363; 

    unsigned long reg_eip, reg_ebp, reg_esp;
    __asm 
    {
here:
      lea eax,here
      mov reg_eip,eax
      mov reg_ebp,ebp
      mov reg_esp,esp
    };

    CONTEXT ctx;
    memset(&ctx,0,sizeof(ctx));
    ctx.Eip=reg_eip;
    ctx.Ebp=reg_ebp;
    ctx.Esp=reg_esp;

    struct _EXCEPTION_POINTERS ex;
    ex.ExceptionRecord=&er;
    ex.ContextRecord=&ctx;
    DebugExceptionhandler::ExceptionFilter(&ex);
  }

  oldRaise(dwExceptionCode,dwExceptionFlags,nNumberOfArguments,lpArguments);
}

#define MakePtr(cast, ptr, addValue) (cast)((DWORD)(ptr) + (DWORD)(addValue))

bool DebugInterceptRaiseException(void)
{
  void *raiseExceptionAddr=GetProcAddress(LoadLibraryA("kernel32.dll"),"RaiseException");

  if (!raiseExceptionAddr)
    return false;

  PIMAGE_DOS_HEADER DOSHeader=(PIMAGE_DOS_HEADER)GetModuleHandleA(0);
  
  if (IsBadReadPtr(DOSHeader,sizeof(PIMAGE_NT_HEADERS)))
    return false;

  if (DOSHeader->e_magic!=0x5A4D)
    return false;

  PIMAGE_NT_HEADERS NTHeader=(PIMAGE_NT_HEADERS)( (DWORD)(DOSHeader)+(DWORD)(DOSHeader->e_lfanew));
  if (NTHeader->Signature!=0x00004550)
    return false;

  PIMAGE_IMPORT_DESCRIPTOR importDesc= (PIMAGE_IMPORT_DESCRIPTOR)((DWORD)(DOSHeader)+(DWORD)(NTHeader->OptionalHeader. DataDirectory[1]. VirtualAddress));
  
  if (importDesc==(PIMAGE_IMPORT_DESCRIPTOR)NTHeader)
    return false;

  while (importDesc->Name)
  {
    PIMAGE_THUNK_DATA thunk=(PIMAGE_THUNK_DATA)( (DWORD)(DOSHeader)+(DWORD)(importDesc->FirstThunk));
    while (thunk->u1.Function)
    {
      if (thunk->u1.Function==(DWORD)raiseExceptionAddr)
      {
        oldRaise=(void(*)(DWORD,DWORD,DWORD,const DWORD*))raiseExceptionAddr;
        MEMORY_BASIC_INFORMATION mbi;
        VirtualQuery(&thunk->u1.Function,&mbi,sizeof(mbi));
        DWORD oldProtect,newProtect;
        newProtect=mbi.Protect;
        newProtect&=~(PAGE_READONLY|PAGE_EXECUTE_READ);
        newProtect|=PAGE_READWRITE;
        VirtualProtect(&thunk->u1.Function,sizeof(PVOID),newProtect,&oldProtect);                
        thunk->u1.Function=(DWORD)MyRaiseException;
        VirtualProtect(&thunk->u1.Function,sizeof(PVOID),oldProtect,&newProtect);               
        return true;
      }

      thunk++;
    }

    importDesc++;
  }
  
  return false;
}
