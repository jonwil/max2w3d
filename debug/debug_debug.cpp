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
// $File: //depot/GeneralsMD/Staging/code/Libraries/Source/debug/debug_debug.cpp $
// $Author: mhoffe $
// $Revision: #2 $
// $DateTime: 2003/07/09 10:57:23 $
//
// ©2003 Electronic Arts
//
// Debug class implementation
//////////////////////////////////////////////////////////////////////////////
#include "_pch.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <shellapi.h>
#include <new>      // needed for placement new prototype
using namespace DebugNamespace;
// a little dummy variable that makes the linker actually include
// us...
extern "C" bool __DebugIncludeInLink1;
bool __DebugIncludeInLink1;

static bool s_assertDone = false;

void Debug::setAssertDone( void )
{
  s_assertDone = true;
}

bool Debug::isAssertDone( void )
{
  bool temp = s_assertDone;
  s_assertDone = false;
  return temp;
}

static void PreStaticInit()
{
  InitializeCriticalSection(&g_CritSect);
  HMODULE hEXE=GetModuleHandle(0);
  Debug* (*Init)()=(Debug* (*)())GetProcAddress(hEXE,"?PreStaticInit@Debug@@CAPAV1@XZ");
  __ASSERT(Init);

  if (!Init)
    Init=Debug::PreStaticInit;

  Debug::InstancePtr=Init();
  atexit(Debug::StaticExit);
}

static void PostStaticInit()
{
  HMODULE hEXE=GetModuleHandle(0);
  void (*Init)()=(void(*)())GetProcAddress(hEXE,"?PostStaticInit@Debug@@CAXXZ");
  __ASSERT(Init);

  if (!Init)
    Init=Debug::PostStaticInit;

  Init();
}
// This part is a little tricky (and not portable to other compilers).
// MSVC initializes all static C++ variables by calling a list of 
// function pointers contained in data segments called .CRT$XCA to
// .CRT$XCZ. We jam in our own two functions at the very beginning
// and end of this list (B and Y respectively since the A and Z segments
// contain list delimiters).
#pragma data_seg(".CRT$XCB")
void *Debug::PreStatic=&::PreStaticInit;
#pragma data_seg(".CRT$XCY")
void *Debug::PostStatic=&::PostStaticInit;
#pragma data_seg()

Debug::LogDescription::LogDescription(const char *fileOrGroup, const char *description)
{
  Debug::InstancePtr->AddLogGroup(fileOrGroup,description);
}

// our global Debug instance
Debug *Debug::InstancePtr;

namespace DebugNamespace
{
  CRITICAL_SECTION g_CritSect;
}

// this constructor is empty on purpose because all construction
// work is done in PreStaticInit (and some in PostStaticInit)
Debug::Debug(void)
{
  curStackFrame = 0;
  hrTranslators = 0;
  numHrTranslators = 0;
  firstIOFactory = 0;
  firstCmdGroup = 0;
  memset(frameHash, 0, sizeof(frameHash));
  nextUnusedFrameHash = 0;
  numAvailableFrameHash = 0;
  firstLogGroup = 0;
  memset(ioBuffer, 0, sizeof(ioBuffer));
  curType = (DebugIOInterface::StringType)(DebugIOInterface::MAX);
  curSource[0] = 0;
  disableAssertsEtc = 0;
  curFrameEntry = 0;
  firstPatternEntry = 0;
  lastPatternEntry = 0;
  curCommandGroup[0] = 0;
  alwaysFlush = false;
  skipStackWalk = false;

  if (DebugIsDebuggerPresent())
  {
    skipStackWalk = true;
  }

  timeStamp = false;
  m_radix = 10;
  m_fillChar = ' ';
  m_fullMemoryDump = false;
  m_logErrors = true;
  m_disableDialogBox = false;
  m_isWindowed = 0;
  RefCount = 0;
  m_displayingDialog = false;
  m_queuedCommands = 0;
  m_numAllocCommands = 0;
  m_numQueuedCommands = 0;
  m_mutex = CreateMutex(0, false, 0);
  SetUnhandledExceptionFilter(DebugExceptionhandler::ExceptionFilter);
  char fnBuffer[512];
  GetModuleFileName(0, fnBuffer, sizeof(fnBuffer));
  char *p = strrchr(fnBuffer, '\\');

  if (p)
  {
    strcpy(p, "\\errors.txt");
  }

  DeleteFile(p?fnBuffer:"errors.txt");
}

Debug *Debug::PreStaticInit(void)
{
  if (!InstancePtr)
    InstancePtr = new(DebugAllocMemory(sizeof(Debug))) Debug;

  InstancePtr->RefCount++;
  return InstancePtr;
}

void Debug::PostStaticInit(void)
{
  static bool postStaticInitDone;

  if (postStaticInitDone)
    return;

  postStaticInitDone=true;
  InstallExceptionHandler();

  // register our default IO classes
  AddIOFactory("con","Console window",DebugIOCon::Create);
  AddIOFactory("flat","Flat local file(s)",DebugIOFlat::Create);
  AddIOFactory("net","Network via named pipe",DebugIONet::Create);
  AddIOFactory("ods","OutputDebugString function",DebugIOOds::Create);

  // add debug command handler
  AddCommands("debug",new (DebugAllocMemory(sizeof(DebugCmdInterfaceDebug))) DebugCmdInterfaceDebug);

  /// exec dbgcmd file
  char ioBufferLocal[2048];

  if (!GetEnvironmentVariable("_EA_RTS_FILENAME",ioBufferLocal,sizeof(ioBufferLocal)))
  {
    const char *cmdline=GetCommandLine();
    const char *p=strstr(cmdline,"-dbgcmd:");
    const char *p2=p?strchr(p,' '):0;

    if (p)
    {
      p+=8;
      if (!p2)
        p2=p+strlen(p);
      strncpy(ioBufferLocal,p,p2-p);
      ioBufferLocal[p2-p]=0;
    }
    else
    {
      GetModuleFileName(0,ioBufferLocal,sizeof(ioBufferLocal));
    }
  }

  char *q=strrchr(ioBufferLocal,'.');

  if (q)
    strcpy(q,".dbgcmd");
  else
    strcat(q,".dbgcmd");

  HANDLE h=CreateFile(ioBufferLocal,GENERIC_READ,FILE_SHARE_READ,0,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,0);

  if (h==INVALID_HANDLE_VALUE)
  {
    h=CreateFile("default.dbgcmd",GENERIC_READ,FILE_SHARE_READ,0,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,0);
  }

  if (h!=INVALID_HANDLE_VALUE)
  {
    char cmdBuffer[512];
    unsigned long ioCur=0,ioUsed=0,cmdCur=0;
    ReadFile(h,ioBufferLocal,sizeof(ioBufferLocal),&ioUsed,0);

    for (;;)
    {
      if (ioCur==ioUsed)
      {
        ReadFile(h,ioBufferLocal,sizeof(ioBufferLocal),&ioUsed,0);
        ioCur=0;
      }
      if (ioCur==ioUsed||ioBufferLocal[ioCur]=='\n'||ioBufferLocal[ioCur]=='\r')
      {
        if (cmdCur)
        {
          InstancePtr->ExecCommand(cmdBuffer,cmdBuffer+cmdCur);
          cmdCur=0;
        }
        if (ioCur==ioUsed)
          break;
        ioCur++;
      }
      else
      {
        if (cmdCur<sizeof(cmdBuffer))
          cmdBuffer[cmdCur++]=ioBufferLocal[ioCur];
        ioCur++;
      }
    }

    CloseHandle(h);
  }
  else
  {
    // exec default commands
    const char *p=DebugGetDefaultCommands();

    while (p&&*p)
    {
      const char *r=strchr(p,'\n');
      if (!r)
        r=p+strlen(p);
      if (p!=r)
      {
        InstancePtr->ExecCommand(p,r);
        p=*r?r+1:0;
      }
    }
  }

  // check: are we using an old dbghelp.dll?
  if (DebugStackwalk::IsOldDbghelp())
  {
    // give a serious hint
    InstancePtr->StartOutput(DebugIOInterface::Other,"");
    *InstancePtr << RepeatChar('=',79) << "\nYou are using an older version of the DBGHELP.DLL library.\n" "Please update to the newest available version in order to\n" "get reliable stack and symbol information.\n\n";

    char buf[256];
    GetModuleFileName((HMODULE)DebugStackwalk::GetDbghelpHandle(),buf,sizeof(buf));
    *InstancePtr << "Hint: The DLL got loaded as:\n" << buf << "\n" << RepeatChar('=',79) << "\n\n";

    // flush output only if there is already an active I/O class
    InstancePtr->FlushOutput(false);
  }
}

void Debug::StaticExit(void)
{
  if (--InstancePtr->RefCount)
  {
    DeleteCriticalSection(&g_CritSect);
    return;
  }

  // yes, we do leave memory 'leaks' but Win32 will take care of these

  // however, I/O classes must be actively shut down
  if (InstancePtr->curType!=DebugIOInterface::StringType::MAX)
    InstancePtr->FlushOutput();

  for (IOFactoryListEntry *io=InstancePtr->firstIOFactory;io;io=io->next)
  {
    if (io->io)
    {
      io->io->Delete();
      io->io=NULL;
    }
  }

  DeleteCriticalSection(&g_CritSect);

  if (InstancePtr->m_logErrors)
  {
    ShellExecute(0, "open", "errors.txt", 0, 0, SW_SHOWNORMAL);
  }
}

Debug& Debug::operator<<(const RepeatChar &c)
{
  int count = c.m_count;

  if (count>=10)
  {
    char help[10];
    memset(help,c.m_char,10);
    while ((count-=10)>=0)
      AddOutput(help,10);
  }
  while (count-->0)
    AddOutput(&c.m_char,1);
  return *this;
}

Debug::Format::Format(const char *format, ...)
{
  va_list va;
  va_start(va,format);
  _vsnprintf(m_buffer,sizeof(m_buffer)-1,format,va);
  va_end(va);
}

Debug::~Debug()
{
  // again, do not put any code in here
}

static void LocalSETranslator(unsigned, struct _EXCEPTION_POINTERS *pExPtrs)
{
  // simply call our regular exception handler
  DebugExceptionhandler::ExceptionFilter(pExPtrs);
}

void Debug::_InstallExceptionHandler(void)
{
  _set_se_translator(LocalSETranslator);
}

void Debug::DisableDialogBox()
{
  InstancePtr->m_disableDialogBox = true;
}

bool Debug::SkipNext(bool doNotSkip)
{
  unsigned help;

  _asm 
  {
    mov eax,[ebp+4]   // return address
    mov help,eax
  };

  return InstancePtr->_SkipNext(help, doNotSkip);
}

bool Debug::_SkipNext(unsigned help, bool doNotSkip)
{
  // this is typically set while an assertion
  // is running
  if (disableAssertsEtc)
    return true;

  EnterCriticalSection(&g_CritSect);
  curStackFrame=help;

  // do we know if to skip the following code?
  FrameHashEntry *e=LookupFrame(curStackFrame);

  if (doNotSkip)
  {
    if (e)
    {
      e->status = Unknown;
    }
    LeaveCriticalSection(&g_CritSect);
    return false;
  }

  if (!e||                // unknown frame, will be added later
       e->status==NoSkip || e->status==NoSkipSilent) // frame known but active
  {
    LeaveCriticalSection(&g_CritSect);
    return false;
  }

  // status is unknown, must update
  if (e->status==Unknown)
    UpdateFrameStatus(*e);

  // now we now wether to skip or not
  LeaveCriticalSection(&g_CritSect);
  return e->status==Skip;
}

bool Debug::LogDERRORs() 
{
  return InstancePtr->m_logErrors;
}

bool Debug::_NoRecursion(void)
{
  InterlockedIncrement((LONG *)&disableAssertsEtc);
  EnterCriticalSection(&g_CritSect);
  return false;
}

Debug& Debug::_AssertBegin(const char *file, int line, const char *func, const char *expr)
{
  // anything to flush first?
  if (curType!=DebugIOInterface::StringType::MAX)
    FlushOutput();

  
  
  // set new output
  __ASSERT(curFrameEntry==NULL);
  curFrameEntry=GetFrameEntry(curStackFrame,FrameTypeAssert,file,line);
  if (curFrameEntry->status==NoSkip || curFrameEntry->status==NoSkipSilent || curFrameEntry->status==Unknown)
  {
    SetPrefixAndRadix("", 10);
    StartOutput(DebugIOInterface::StringType::Assert,"%s(%i)",
                  curFrameEntry->fileOrGroup,
                  curFrameEntry->line);
    ++curFrameEntry->hits;

    // if there is a \code\ section in the filename truncate
    // everything before that (including \code\)
    const char *p=strstr(file,"\\code\\");
    p=p?p+6:file;

    const int TIME_BUFFER_SIZE = 129;
    char timeBuffer[TIME_BUFFER_SIZE];
    GetTimeFormat(LOCALE_USER_DEFAULT, 0, 0, 0, timeBuffer, TIME_BUFFER_SIZE - 1);
    timeBuffer[TIME_BUFFER_SIZE - 1] = 0;

    *InstancePtr << "\n" << RepeatChar('=',80) << "\nAssertion failed in " << p << ", line " << line << " at " << timeBuffer
             << ",\nexpression " << expr;
  }

  return *InstancePtr;
}

// little helper to get app window
static BOOL __stdcall EnumThreadWndProc(HWND hwnd, LPARAM lParam)
{
  *(HWND *)lParam=hwnd;
  return false;
}

bool Debug::AssertDone(AssertMode mode)
{
  // did we have an active assertion?
  if (curType==DebugIOInterface::StringType::Assert)
  {
    __ASSERT(curFrameEntry!=NULL);

    // hit info?
    if (curFrameEntry->hits>1)
      (*this) << " (hit #" << curFrameEntry->hits << ")";

    // need CR?
    if (!ioBuffer[curType].lastWasCR)
      operator<<("\n");

    // yes, duplicate message
      const char *addInfo=
        mode==ASSERT_FATAL
        ?"\nBecause of the severity of this error the "
        "game will now exit."
        :"";
    char *help=(char *)DebugAllocMemory(ioBuffer[curType].used+strlen(addInfo)+1);
    strcpy(help,ioBuffer[curType].buffer+84);
    strcat(help,addInfo);
    
    // First hit? Then do a stack trace
    if (!skipStackWalk||mode==ASSERT_FATAL)
    {
      DebugStackwalk::Signature sig;
      if (m_stackWalk.StackWalk(sig, 0, mode == ASSERT_FATAL))
        (*this) << sig;
    }

    // ... and flush out
    operator<<("\n\n");
    FlushOutput();

    if (mode == ASSERT_REGULAR)
    {
      bool showBox = false;
      if (IsWindowed()&&curFrameEntry->status!=NoSkipSilent) 
      {
        showBox = true;
      }
      if (m_disableDialogBox) 
      {
        showBox = false;
      }

      if (showBox)
      {
        // now display message, wait for user input
        FrameHashEntry * saveCurFrameEntry = curFrameEntry;
        m_displayingDialog=true;
        DebugShow res = DebugShowAssert("Assertion failed",help);
        m_displayingDialog=false;
        curFrameEntry = saveCurFrameEntry;

        switch(res)
        {
          case Skip:
            setAssertDone();
            break;
          case Break:
            setAssertDone();
            _asm int 0x03;
            break;
          case Abort:
              curFrameEntry=0;
              LeaveCriticalSection(&g_CritSect);
              exit(1);
              break;
          case IgnoreAll:
            {
              // build 'pattern'
              char help2[200];
              __ASSERT(strlen(curFrameEntry->fileOrGroup)<190);
              wsprintf(help2,"%s(%i)",curFrameEntry->fileOrGroup,
                                     curFrameEntry->line);
              AddPatternEntry(FrameTypeAssert,false,help2);
              curFrameEntry->status=Skip;
              setAssertDone();
            }
            break;
          case Silent:
            {
              // build 'pattern'
              char help2[200];
              __ASSERT(strlen(curFrameEntry->fileOrGroup)<190);
              wsprintf(help2,"%s(%i)",curFrameEntry->fileOrGroup,
                                     curFrameEntry->line);
              AddPatternEntry(FrameTypeAssert,false,help2);
              curFrameEntry->status=NoSkipSilent;
              setAssertDone();
            }
            break;
        }
      }
      else 
      {
        // we're running fullscreen

        // hit too often?
        if (curFrameEntry->hits==MAX_ASSERT_HITS)
        {
          // yup, turn off then
          StartOutput(DebugIOInterface::StringType::Other,"");
          *this << "Assert hit too often - turning check off.\n";
          FlushOutput();

          // build 'pattern'
          char help2[200];
          __ASSERT(strlen(curFrameEntry->fileOrGroup)<190);
          wsprintf(help2,"%s(%i)",curFrameEntry->fileOrGroup,
                                 curFrameEntry->line);
          AddPatternEntry(FrameTypeAssert,false,help2);

          curFrameEntry->status=Skip;
        }
      }
    }
    else
    {
      FlushIO();
      HWND appHWnd=0;
      EnumThreadWindows(GetCurrentThreadId(),EnumThreadWndProc,(LPARAM)&appHWnd);

      if (appHWnd)
        ShowWindow(appHWnd,SW_MINIMIZE);

      MessageBox(0,help,"Game crash",MB_OK|MB_ICONSTOP|MB_SYSTEMMODAL|MB_SETFOREGROUND);
      curFrameEntry = 0;
      LeaveCriticalSection(&g_CritSect);
      FlushIO();
      _exit(1);
      return false;
    }
  }

  curFrameEntry=NULL;
  LeaveCriticalSection(&g_CritSect);
  InterlockedDecrement((LONG *)&disableAssertsEtc);
  return false;
}

Debug& Debug::_LogBegin(const char *fileOrGroup)
{
  WaitForSingleObject(m_mutex, 100);

  // anything to flush first?
  if (curType!=DebugIOInterface::StringType::MAX&&
      (curType!=DebugIOInterface::StringType::Log||
      m_lastLogThreadId != GetCurrentThreadId()))
    FlushOutput();

  // set new output
  __ASSERT(curFrameEntry==NULL);
  curFrameEntry=GetFrameEntry(curStackFrame,FrameTypeLog,fileOrGroup,0);
  if (curFrameEntry->status==NoSkip||curFrameEntry->status==NoSkipSilent||curFrameEntry->status==Unknown)
  {
    SetPrefixAndRadix("",10);
    ++curFrameEntry->hits;

    // we're doing all this extra work so that DLOGs can be spread across
    // multiple calls
    if (curType==DebugIOInterface::StringType::Log&&
        strcmp(curSource,curFrameEntry->fileOrGroup))
      FlushOutput();

    if (curType!=DebugIOInterface::StringType::Log)
      StartOutput(DebugIOInterface::StringType::Log,"%s",
                    curFrameEntry->fileOrGroup);
  }
  else if (curType!=DebugIOInterface::StringType::MAX)
    FlushOutput();
  
  return *this;
}

bool Debug::LogDone(void)
{
  // we're not flushing here on intention!
  curFrameEntry=NULL;
  LeaveCriticalSection(&g_CritSect);
  InterlockedDecrement((LONG *)&disableAssertsEtc);
  ReleaseMutex(m_mutex);
  return false;
}

Debug& Debug::_CrashBegin(const char *file, int line, const char *func)
{
  // anything to flush first?
  if (curType!=DebugIOInterface::StringType::MAX)
    FlushOutput();

  // set new output
  __ASSERT(curFrameEntry==NULL);
  curFrameEntry=GetFrameEntry(curStackFrame,FrameTypeCrash,file,line);
  if (curFrameEntry->status==NoSkip||curFrameEntry->status==NoSkipSilent||curFrameEntry->status==Unknown)
  {
    SetPrefixAndRadix("",10);
    StartOutput(DebugIOInterface::StringType::Crash,"%s(%i)",file,line);
    ++curFrameEntry->hits;

    *this << "\n" << RepeatChar('=',80) << "\n";
    if (file)
    {
      // if there is a \code\ section in the filename truncate
      // everything before that (including \code\)
      const char *p=strstr(file,"\\code\\");
      p=p?p+6:file;

      const int TIME_BUFFER_SIZE = 129;
      char timeBuffer[TIME_BUFFER_SIZE];
      GetTimeFormat(LOCALE_USER_DEFAULT, 0, 0, 0, timeBuffer, TIME_BUFFER_SIZE - 1);
      timeBuffer[TIME_BUFFER_SIZE - 1] = 0;

      *this << "Error in " << p << ", line " << line << " at " << timeBuffer
               << ", reason:\n";
    }
  }

  return *this;
}

namespace DebugExceptionFilter
{
  int WriteMiniDump(unsigned int code, struct _EXCEPTION_POINTERS * ep, bool fullMemoryDump = false)
  {
    DebugWriteMiniDump(ep, fullMemoryDump);
    return 1;
  }
}

bool Debug::CrashDone(CrashMode mode)
{
  // did we have an active assertion?
  if (curType==DebugIOInterface::StringType::Crash)
  {
    __ASSERT(curFrameEntry!=NULL);

    // hit info?
    if (curFrameEntry->hits>1&&mode!=CRASH_ERROR)
      (*this) << " (hit #" << curFrameEntry->hits << ")";

    // need CR?
    if (!ioBuffer[curType].lastWasCR)
      operator<<("\n");

    // duplicate message
    const char *addInfo=
      mode==CRASH_FATAL
      ?"\nBecause of the severity of this error the "
      "game will now exit."
      :"";

    // First hit? Then do a stack trace
    if ((!skipStackWalk&&mode!=CRASH_ERROR)||mode==CRASH_FATAL)
    {
      DebugStackwalk::Signature sig;
      if (m_stackWalk.StackWalk(sig,0,mode==CRASH_FATAL)) 
        (*this) << sig;
    }

    char *help=(char *)DebugAllocMemory(ioBuffer[curType].used+strlen(addInfo)+1);
    strcpy(help,ioBuffer[curType].buffer+84);
    strcat(help,addInfo);
    
    // ... and flush out
    operator<<("\n\n");
    FlushOutput();

    // now display message, wait for user input
    if (mode == CRASH_REGULAR)
    {
      if (IsWindowed()&&curFrameEntry->status!=NoSkipSilent&&!m_disableDialogBox)
      {
        m_displayingDialog=true;
        DebugShow res=DebugShowAssert("Error hit",help);
        m_displayingDialog=false;
        switch(res)
        {
        case Skip:
          {
            setAssertDone();
            break;
          }
        case Break:
          {
            setAssertDone();
            _asm int 0x03;
            break;
          }
        case Abort:
          {
            curFrameEntry=0;
            LeaveCriticalSection(&g_CritSect);
            exit(1);
            break;
          }
        case IgnoreAll:
          {
            setAssertDone();
            char help2[200];
            __ASSERT(strlen(curFrameEntry->fileOrGroup)<190);
            wsprintf(help2,"%s(%i)",curFrameEntry->fileOrGroup,curFrameEntry->line);
            AddPatternEntry(FrameTypeAssert,false,help2);
            curFrameEntry->status=Skip;
          }
          break;
        case Silent:
          {

            setAssertDone();
            char help2[200];
            __ASSERT(strlen(curFrameEntry->fileOrGroup)<190);
            wsprintf(help2,"%s(%i)",curFrameEntry->fileOrGroup,curFrameEntry->line);
            AddPatternEntry(FrameTypeAssert,false,help2);
            curFrameEntry->status=NoSkipSilent;
          }
          break;
        }
      }
      else
      {
        if (curFrameEntry->hits==MAX_ASSERT_HITS)
        {

          StartOutput(DebugIOInterface::Other,"");
          *this << "Error hit too often - turning check off.\n";
          FlushOutput();
          char help2[200];
          __ASSERT(strlen(curFrameEntry->fileOrGroup)<190);
          wsprintf(help2,"%s(%i)",curFrameEntry->fileOrGroup,curFrameEntry->line);
          AddPatternEntry(FrameTypeCrash,false,help2);
          curFrameEntry->status=Skip;
        }
      }
    }
    else
    {
      if (mode == CRASH_ERROR)
      {
        if (m_logErrors)
        {
          void *file = CreateFile("errors.txt", GENERIC_WRITE, 0, 0, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);
          SetFilePointer(file, 0, 0, FILE_END);
          unsigned long dwDummy;
          const char *separator = "\r\n---------------------------------------------------------------\r\n\r\n";
          WriteFile(file, separator, strlen(separator), &dwDummy, 0);
          WriteFile(file, help, strlen(help), &dwDummy, 0);
          CloseHandle(file);
        }
      }
      else
      {
        FlushIO();
        HWND appHWnd=0;
        EnumThreadWindows(GetCurrentThreadId(),EnumThreadWndProc,(LPARAM)&appHWnd);

        if (appHWnd)
          ShowWindow(appHWnd,SW_MINIMIZE);

        MessageBox(0,help,"Game crash",MB_OK|MB_ICONSTOP|MB_SYSTEMMODAL|MB_SETFOREGROUND);
        curFrameEntry = 0;
        LeaveCriticalSection(&g_CritSect);
        FlushIO();
        RaiseException( EXCEPTION_HANDLE_OUR_CRASH_DIALOG, 0, 0, 0 );
        _exit(1);
      }
    }
  }

  curFrameEntry=NULL;
  LeaveCriticalSection(&g_CritSect);
  InterlockedDecrement((LONG *)&disableAssertsEtc);
  return false;
}

Debug& Debug::operator<<(const char *str)
{
  if (curType==DebugIOInterface::StringType::MAX)
    // yes, this is valid and simply means not to
    // write anything...
    return *this;

  // buffer large enough?
  if (!str)
    str="[NULL]";
  else if (!*str)
    return *this;

  unsigned len=strlen(str);

  // forced width?
  if ((int)len<m_width)
  {
    for (int k=(int)len;k<m_width;k++)
      AddOutput(&m_fillChar,1);
  }

  // reset width after each insertion
  m_width=0;

  AddOutput(str,len);

  return *this;
}

void Debug::SetPrefixAndRadix(const char *prefix, int radix)
{
  strncpy(m_prefix,prefix?prefix:"",sizeof(m_prefix)-1);
  m_prefix[sizeof(m_prefix)-1]=0;
  m_radix=radix;
}

Debug& Debug::operator<<(int val)
{
  // usually having a fixed size buffer and a function
  // that doesn't check for buffer overflow isn't a good idea
  // but in this case we know how long it can be at max...
  char help[1+32+1]; // sign, 32 digits (binary), NUL
  AddOutput(m_prefix,strlen(m_prefix));
  return (*this) << _itoa(val,help,m_radix);
}

Debug& Debug::operator<<(unsigned val)
{
  // usually having a fixed size buffer and a function
  // that doesn't check for buffer overflow isn't a good idea
  // but in this case we know how long it can be at max...
  char help[32+1]; // 32 digits, NUL
  AddOutput(m_prefix,strlen(m_prefix));
  return (*this) << _ultoa(val,help,m_radix);
}

Debug& Debug::operator<<(long val)
{
  // usually having a fixed size buffer and a function
  // that doesn't check for buffer overflow isn't a good idea
  // but in this case we know how long it can be at max...
  char help[1+32+1]; // sign, 32 digits, NUL
  AddOutput(m_prefix,strlen(m_prefix));
  return (*this) << _itoa(val,help,m_radix);
}

Debug& Debug::operator<<(unsigned long val)
{
  // usually having a fixed size buffer and a function
  // that doesn't check for buffer overflow isn't a good idea
  // but in this case we know how long it can be at max...
  char help[32+1]; // 32 digits, NUL
  AddOutput(m_prefix,strlen(m_prefix));
  return (*this) << _ultoa(val,help,m_radix);
}

Debug& Debug::operator<<(bool val)
{
  return (*this) << (val?"true":"false");
}

Debug& Debug::operator<<(float val)
{
  /// @todo_opt shouldn't use snprintf here - brings in most of the old C IO lib...
  char help[200];
  _snprintf(help,sizeof(help),"%f",val);
  return (*this) << help;
}

Debug& Debug::operator<<(double val)
{
  /// @todo_opt shouldn't use snprintf here - brings in most of the old C IO lib...
  char help[200];
  _snprintf(help,sizeof(help),"%f",val);
  return (*this) << help;
}

Debug& Debug::operator<<(short val)
{
  // usually having a fixed size buffer and a function
  // that doesn't check for buffer overflow isn't a good idea
  // but in this case we know how long it can be at max...
  char help[1+16+1]; // sign, 16 digits, NUL
  AddOutput(m_prefix,strlen(m_prefix));
  return (*this) << _itoa(val,help,m_radix);
}

Debug& Debug::operator<<(unsigned short val)
{
  // usually having a fixed size buffer and a function
  // that doesn't check for buffer overflow isn't a good idea
  // but in this case we know how long it can be at max...
  char help[16+1]; // 16 digits, NUL
  AddOutput(m_prefix,strlen(m_prefix));
  return (*this) << _itoa(val,help,m_radix);
}

Debug& Debug::operator<<(__int64 val)
{
  // usually having a fixed size buffer and a function
  // that doesn't check for buffer overflow isn't a good idea
  // but in this case we know how long it can be at max...
  char help[1+64+1]; // sign, 64 digits, NUL
  AddOutput(m_prefix,strlen(m_prefix));
  return (*this) << _i64toa(val,help,m_radix);
}

Debug& Debug::operator<<(unsigned __int64 val)
{
  // usually having a fixed size buffer and a function
  // that doesn't check for buffer overflow isn't a good idea
  // but in this case we know how long it can be at max...
  char help[64+1]; // sign, 64 digits, NUL
  AddOutput(m_prefix,strlen(m_prefix));
  return (*this) << _ui64toa(val,help,m_radix);
}

Debug& Debug::operator<<(const void *ptr)
{
  (*this) << "ptr:";
  if (ptr)
  {
    char help[9];
    (*this) << "0x" << _ultoa((unsigned long)ptr,help,16);
  }
  else
    (*this) << "NULL";
  return *this;
}

Debug& Debug::operator<<(const MemDump &dump)
{
  if (curType==DebugIOInterface::StringType::MAX)
    return *this;

  // need CR?
  if (!ioBuffer[curType].lastWasCR)
    operator<<("\n");

  // How many items per line? We're assuming an output
  // width of 73 chars. Left border is address thus
  // leaving 65 chars effectively. If character dump is
  // enabled then an additional space is needed (64 chars
  // then).
  unsigned itemPerLine=(dump.m_withChars?64:65)/
                          (1+2*dump.m_bytePerItem+(dump.m_withChars?1:0));
  if (!itemPerLine)
    itemPerLine=1;

  // now dump line by line
  const unsigned char *cur=dump.m_startPtr;
  for (unsigned i=0;i<dump.m_numItems;i+=itemPerLine,cur+=itemPerLine*dump.m_bytePerItem)
  {
    // address
    char buf[9];
    sprintf(buf,"%08x",dump.m_absAddr?unsigned(cur):cur-dump.m_startPtr);
    operator<<(buf);

    // items
    const unsigned char *curByte=cur;
    for (unsigned k=0;k<itemPerLine;k++,curByte+=dump.m_bytePerItem)
    {
      operator<<(" ");

      if (k+i>=dump.m_numItems)
      {
        for (unsigned l=dump.m_bytePerItem;l;--l)
          operator<<("  ");
      }
      else if (IsBadReadPtr(curByte,dump.m_bytePerItem))
      {
        for (unsigned l=dump.m_bytePerItem;l;--l)
          operator<<("??");
      }
      else
      {
        curByte+=dump.m_bytePerItem;
        for (unsigned l=0;l<dump.m_bytePerItem;++l)
        {
          sprintf(buf,"%02x",*--curByte);
          operator<<(buf);
        }
      }
    }

    // characters
    if (!dump.m_withChars)
      continue;
    operator<<(" ");
    curByte=cur;
    for (k=0;k<itemPerLine;k++,curByte+=dump.m_bytePerItem)
    {
      if (k+i>=dump.m_numItems)
        break;
      else if (IsBadReadPtr(curByte,dump.m_bytePerItem))
      {
        for (unsigned l=dump.m_bytePerItem;l;--l)
          operator<<("?");
      }
      else
      {
        buf[1]=0;
        for (unsigned l=0;l<dump.m_bytePerItem;++l)
        {
          *buf=curByte[l]>' '?curByte[l]:'.';
          operator<<(buf);
        }
      }
    }

    operator<<("\n");
  }

  return *this;
}

Debug& Debug::operator<<(HResult hres)
{
  for (unsigned k=0;k<numHrTranslators;k++)
    if (hrTranslators[k].func(*this,hres.m_hresult,hrTranslators[k].user))
      return *this;
  (*this) << "HResult:0x";
  char help[9];
  return (*this) << _ultoa(hres.m_hresult,help,16);
}

bool Debug::_IsLogEnabled(const char *fileOrGroup)
{
  // now this isn't great but since IsLogEnabled is supposed
  // to be used from the D_ISLOG macros only and those guarantee
  // that we are having real static strings let's use
  // that strings address as frame address...
  FrameHashEntry *e=LookupFrame((unsigned)fileOrGroup);
  if (!e)
    e=AddFrameEntry((unsigned)fileOrGroup,FrameTypeLog,fileOrGroup,0);
  if (e->status==Unknown)
    UpdateFrameStatus(*e);
  return e->status==NoSkip||e->status==NoSkipSilent;
}

bool Debug::_IsDisplayingDialogBox()
{
  return m_displayingDialog;
}

void Debug::_AddHResultTranslator(unsigned prio, HResultTranslator func, void *user)
{
  // bail out if invalid parameter passed in
  if (!func)
    return;

  // just remove it first (if it's not in there nothing is done)
  // necessary in case we want to 'change' the priority of an
  // existing HR translator
  _RemoveHResultTranslator(func,user);

  // now find the right place to insert the translator
  // (slow but this function is not time critical)
  for (unsigned k=0;k<numHrTranslators;++k)
    if (hrTranslators[k].prio<prio)
      break;

  // grow & move
  hrTranslators=(HResultTranslatorEntry *)
    DebugReAllocMemory(hrTranslators,(numHrTranslators+1)*sizeof(HResultTranslatorEntry));
  memmove(hrTranslators+k+1,hrTranslators+k,(numHrTranslators-k)*sizeof(void *));

  // add new
  ++numHrTranslators;
  hrTranslators[k].prio=prio;
  hrTranslators[k].func=func;
  hrTranslators[k].user=user;
}

void Debug::_RemoveHResultTranslator(HResultTranslator func, void *user)
{
  // bail out if invalid parameter passed in
  if (!func)
    return;

  // look for func/user pair
  for (unsigned k=0;k<numHrTranslators;++k)
    if (hrTranslators[k].func==func&&
        hrTranslators[k].user==user)
    {
      // remove it
      memmove(hrTranslators+k,hrTranslators+k+1,
        (numHrTranslators-k-1)*sizeof(void *));
      --hrTranslators;
      hrTranslators=(HResultTranslatorEntry *)
        DebugReAllocMemory(hrTranslators,numHrTranslators*sizeof(HResultTranslatorEntry));
    }
}

bool Debug::_AddIOFactory(const char *io_id, const char *descr, DebugIOInterface* (*func)(void))
{
  // bail out if invalid parameters passed in
  if (!io_id||!func)
    return true;
  
  // allocate & init new list entry
  IOFactoryListEntry *entry=(IOFactoryListEntry *)
                      DebugAllocMemory(sizeof(IOFactoryListEntry));
  entry->next=firstIOFactory;
  entry->ioID=io_id;
  entry->descr=descr;
  entry->factory=func;
  entry->io=NULL;
  entry->input=NULL;
  entry->inputAlloc=0;
  entry->inputUsed=0;

  // add to list
  firstIOFactory=entry;

  return true;
}

bool Debug::_AddCommands(const char *cmdgroup, DebugCmdInterface *cmdif)
{
  // bail out if invalid parameters passed in
  if (!cmdgroup||!cmdif)
    return true;

  // walk to end of list, add there (unless interface pointer already in list)
  CmdInterfaceListEntry **listptr=&firstCmdGroup;
  while (*listptr)
  {
    if ((*listptr)->cmdif==cmdif)
      // interface already in list, don't add twice
      return true;
    listptr=&((*listptr)->next);
  }
  
  // allocate & init new list entry
  CmdInterfaceListEntry *entry=(CmdInterfaceListEntry *)
                      DebugAllocMemory(sizeof(CmdInterfaceListEntry));
  entry->next=NULL;
  entry->group=cmdgroup;
  entry->cmdif=cmdif;

  // add to list
  *listptr=entry;

  return true;
}

void Debug::_RemoveCommands(DebugCmdInterface *cmdif)
{
  // bail out if invalid parameter passed in
  if (!cmdif)
    return;

  // walk the list, search for interface pointer
  CmdInterfaceListEntry **listptr=&firstCmdGroup;
  while (*listptr)
  {
    if ((*listptr)->cmdif==cmdif)
    {
      // found it, now remove it
      CmdInterfaceListEntry *cur=*listptr;
      *listptr=cur->next;

      // free list entry
      DebugFreeMemory(cur);

      // done
      break;
    }
    listptr=&((*listptr)->next);
  }
}

bool Debug::_Command(const char *cmd)
{
  DFAIL_IF(!cmd) return false;
  return ExecCommand(cmd,cmd+strlen(cmd));
}

void Debug::_SetCurrentCommandFrame(int frame)
{
  while (m_numQueuedCommands>0&&
    m_queuedCommands[m_numQueuedCommands-1].frame<=frame)
  {
    char *cmd=m_queuedCommands[--m_numQueuedCommands].command;
    size_t len=strlen(cmd);
    char *p=cmd;
    while (len>0&&*p!=':')
    {
      --len;
      ++p;
    }
    if (len>1)
      ExecCommand(p+1,p+len);
    DebugFreeMemory(cmd);
  }
}

int Debug::_DebugGets(char *buf, int buflen, bool &anyInput)
{
  for (IOFactoryListEntry *cur=firstIOFactory;cur;cur=cur->next)
  {
    if (!cur->io)
      continue;

    bool hadInput=false;
    if (!cur->io->CanRead()) 
    {
      continue;
    }
    anyInput = true;
    for (;;)
    {
      if (cur->inputAlloc-cur->inputUsed<64)
        cur->input=(char *)DebugReAllocMemory(cur->input,(cur->inputAlloc+=64)+1);
      int numChars=cur->io->Read(cur->input+cur->inputUsed,cur->inputAlloc-cur->inputUsed);
      if (!numChars)
        break;
      cur->inputUsed+=numChars;
      cur->input[cur->inputUsed]=0;
      hadInput=true;
    } 
    if (!hadInput)
      continue;
    anyInput = true; 
    while (true)
    {
      char *p=strchr(cur->input,'\n');
      if (!p)
        break;
      int numChars = p-cur->input;
      if (numChars>buflen-1) 
      {
        numChars = buflen-1;
      }
      strncpy(buf, cur->input, numChars);
      buf[numChars] = 0;
      strcpy(cur->input,p+1);
      cur->inputUsed=strlen(cur->input);
      return numChars;
    }
  }

  return 0;
}

void Debug::_Update(void)
{
  // check all existing IO interfaces
  for (IOFactoryListEntry *cur=firstIOFactory;cur;cur=cur->next)
  {
    if (!cur->io)
      continue;

    // any input?
    bool hadInput=false;
    for (;;)
    {
      if (cur->inputAlloc-cur->inputUsed<64)
        // must grow input buffer...
        cur->input=(char *)DebugReAllocMemory(cur->input,(cur->inputAlloc+=64)+1);
      int numChars=cur->io->Read(cur->input+cur->inputUsed,cur->inputAlloc-cur->inputUsed);
      if (!numChars)
        break;

      cur->inputUsed+=numChars;
      cur->input[cur->inputUsed]=0;
      hadInput=true;
    } 
    
    if (!hadInput)
      // skip then
      continue;

    // else look for completed commands and try to process them
    for (;;)
    {
      char *p=strchr(cur->input,'\n');
      if (!p)
        break;

      ExecCommand(cur->input,p);
      strcpy(cur->input,p+1);
      cur->inputUsed=strlen(cur->input);
    }
  }
}

Debug::FrameHashEntry* Debug::AddFrameEntry(unsigned addr, unsigned type,
                                            const char *fileOrGroup, int line)
{
  __ASSERT(LookupFrame(addr)==NULL);

  // get new entry
  if (!numAvailableFrameHash)
  {
    numAvailableFrameHash=FRAME_HASH_ALLOC_COUNT;
    nextUnusedFrameHash=(FrameHashEntry *)
      DebugAllocMemory(numAvailableFrameHash*sizeof(FrameHashEntry));
  }
  FrameHashEntry *e=nextUnusedFrameHash++;
  --numAvailableFrameHash;

  // fill entry
  e->next=frameHash[addr%FRAME_HASH_SIZE];
  e->frameAddr=addr;
  e->frameType=type;
  e->line=line;
  e->status=Unknown;
  e->hits=0;

  // log?
  if (type&FrameTypeLog)
  {
    e->fileOrGroup=AddLogGroup(fileOrGroup,NULL);
  }
  else
  {
    // no, just add file name (without path though)
    if (fileOrGroup)
    {
      const char *p=fileOrGroup,*q=fileOrGroup;
      while (*q)
      {
        if (*q=='\\'||*q=='/')
          p=q+1;
        ++q;
      }
      e->fileOrGroup=p;
    }
    else
    {
      e->fileOrGroup=0;
    }
  }

  // add to hash
  frameHash[addr%FRAME_HASH_SIZE]=e;
  return e;
}

void Debug::UpdateFrameStatus(FrameHashEntry &entry)
{
  // build pattern match entry
  char help[512];
  if (entry.frameType==FrameTypeAssert||
      entry.frameType==FrameTypeCrash)
    wsprintf(help,"%s(%i)",entry.fileOrGroup,entry.line);
  else
    strcpy(help,entry.fileOrGroup);
  
  // update frame status
  bool active=entry.frameType!=FrameTypeLog;
  for (PatternListEntry *cur=firstPatternEntry;cur;cur=cur->next)
  {
    if (!(cur->frameTypes&entry.frameType))
      continue;
    if (SimpleMatch(help,cur->pattern))
      active=cur->isActive;
  }
  if (entry.status==Unknown||(entry.status==Skip)==active)
    entry.status=active?NoSkip:Skip;
}

const char *Debug::AddLogGroup(const char *fileOrGroup, const char *descr)
{
  // helper buffer for stripping down fileOrGroup
  char help[200];

  // do we need to strip down fileOrGroup?
  const char *p=strrchr(fileOrGroup,'\\');
  if (!p)
  {
    p=strrchr(fileOrGroup,'/');
  }
  const char *q=strchr(p?p:fileOrGroup,'.');
  if (p||q)
  {
    // this extracts everything beyond the last backslash
    // up to the first dot
    p=p?p+1:fileOrGroup;
    if (!q) q=p+strlen(p);
    if (q-p>=sizeof(help))
      q=p+sizeof(help)-1;
    memcpy(help,p,q-p);
    help[q-p]=0;
  }
  else
  {
    strcpy(help,fileOrGroup);
  }
  strlwr(help);
  fileOrGroup=help;

  // is that log group known?
  for (KnownLogGroupList *cur=firstLogGroup;cur;cur=cur->next)
  {
    if (!strcmp(cur->nameGroup,fileOrGroup))
    {
      // yes, return translated name
      return cur->nameGroup;
    }
  }

  // no, add new entry
  cur=(KnownLogGroupList *)DebugAllocMemory(sizeof(KnownLogGroupList));
  cur->next=firstLogGroup;
  cur->nameGroup=(char *)DebugAllocMemory(strlen(fileOrGroup)+1);
  strcpy(cur->nameGroup,fileOrGroup);
  if (descr)
  {
    cur->descr=(char *)DebugAllocMemory(strlen(descr)+1);
    strcpy(cur->descr,descr);
  }
  else
  {
    cur->descr=0;
  }
  firstLogGroup=cur;
  return cur->nameGroup;
}

const char *Debug::GetIOBuffer(DebugIOInterface::StringType type)
{
  __ASSERT(type < DebugIOInterface::StringType::MAX);
  return ioBuffer[curType].buffer;
}

void Debug::StartOutput(DebugIOInterface::StringType type, const char *fmt, ...)
{
  if (curType==DebugIOInterface::Log)
    FlushOutput();
  __ASSERT(curType==DebugIOInterface::StringType::MAX);
  curType=type;

  // potentially dangerous (fixed string buffer...)
  va_list va;
  va_start(va,fmt);
  int numChars = wvsprintf(curSource,fmt,va);
  va_end(va);
  __ASSERT(numChars<sizeof(curSource)-1);
}

void Debug::AddOutput(const char *str, unsigned remainingLen)
{
  // bail out if no valid destination type
  // (valid, can happen if hitting a disabled log for the first time)
  if (curType==DebugIOInterface::StringType::MAX)
    return;

  while (remainingLen)
  {
    // if we're doing timestamps we have to split at each '\n'
    unsigned len;
    if (timeStamp)
    {
      // add timestamp now?
      if (ioBuffer[curType].lastWasCR)
      {
        SYSTEMTIME systime;
        GetLocalTime(&systime);

        char ts[40];
        wsprintf(ts,"[%02i:%02i.%02i.%03i] ",systime.wHour,systime.wMinute,
                      systime.wSecond,systime.wMilliseconds);

        unsigned tsLen=strlen(ts);
        memcpy(ioBuffer[curType].buffer+ioBuffer[curType].used,ts,tsLen+1);
        ioBuffer[curType].used+=tsLen;
      }

      // search for next '\n'
      const char *p;
      for (p=str;p!=str+remainingLen;p++)
      {
        if (*p=='\n')
        {
          p++;
          break;
        }
      }
      len=p-str;
    }
    else
      len=remainingLen;

    unsigned numLF=0;
    for (unsigned k=0;k<len;k++)
      if (str[k]=='\n')
        numLF++;

    if (ioBuffer[curType].used+len+numLF+64>=ioBuffer[curType].alloc)
    {
      // no, must grow buffer
      ioBuffer[curType].alloc+=len+numLF+1024;
      ioBuffer[curType].buffer=(char *)
          DebugReAllocMemory(ioBuffer[curType].buffer,ioBuffer[curType].alloc);
    }

    // add to buffer (with NUL)
    if (numLF)
    {
      const char *src=str;
      char *dst=ioBuffer[curType].buffer+ioBuffer[curType].used;
      for (unsigned j=0;j<len;j++)
      {
        *dst++=*src++;
        if (dst[-1]=='\n')
        {
          dst[-1]='\r';
          *dst++='\n';
        }
      }
      *dst=0;
      ioBuffer[curType].used+=len+numLF;
    }
    else
    {
      memcpy(ioBuffer[curType].buffer+ioBuffer[curType].used,str,len+1);
      ioBuffer[curType].used+=len;
    }

    // last char CR?
    ioBuffer[curType].lastWasCR=str[len-1]=='\n';
    str+=len;
    remainingLen-=len;

    // are we writing a log string?
    if (curType==DebugIOInterface::Log&&ioBuffer[curType].lastWasCR)
    {
      FlushOutput();
      curType=DebugIOInterface::Log;
    }
  }
}

void Debug::FlushIO(void)
{
  for (IOFactoryListEntry *cur=firstIOFactory;cur;cur=cur->next)
 {
    if (cur->io)
    {
      cur->io->Write(curType,curSource,0);
      cur->io->EmergencyFlush();
    }
  }
}

void Debug::FlushOutput(bool defaultLog)
{
  if (curType==DebugIOInterface::MAX)
  {
    return;
  }

  // bail out early if buffer is still empty
  if (!ioBuffer[curType].used)
  {
    curType=DebugIOInterface::StringType::MAX;
    return;
  }

  // need CR?
  if (!ioBuffer[curType].lastWasCR)
    operator<<("\n");

  // send string to all active I/O interfaces
  bool hadWrite=!defaultLog;
  for (IOFactoryListEntry *cur=firstIOFactory;cur;cur=cur->next)
  {
    if (!cur->io)
      continue;

    hadWrite=true;
    cur->io->Write(curType,curSource,ioBuffer[curType].buffer);

    if (alwaysFlush)
      cur->io->Write(curType,curSource,NULL);
  }

  // written nowhere?
  if (!hadWrite&&curType!=DebugIOInterface::StringType::StructuredCmdReply)
  {
#ifdef HAS_LOGS
    // then force output to a very simple default log file
    // (non-Release builds only)
    HANDLE h=CreateFile("default.log",GENERIC_WRITE,0,NULL,
                        OPEN_ALWAYS,FILE_ATTRIBUTE_NORMAL,NULL);
    SetFilePointer(h,0,NULL,FILE_END);
    DWORD dwDummy;
    WriteFile(h,ioBuffer[curType].buffer,strlen(ioBuffer[curType].buffer),&dwDummy,NULL);
    CloseHandle(h);
#endif
  }

  // empty buffer etc.
  ioBuffer[curType].used=0;
  *ioBuffer[curType].buffer=0;
  curType=DebugIOInterface::StringType::MAX;
  *curSource=0;
}

void Debug::AddPatternEntry(unsigned types, bool isActive, const char *pattern)
{
  __ASSERT(pattern);

  // alloc new pattern entry
  PatternListEntry *cur=(PatternListEntry *)
      DebugAllocMemory(sizeof(PatternListEntry));

  // init
  cur->next=NULL;
  cur->frameTypes=types;
  cur->isActive=isActive;
  cur->pattern=(char *)DebugAllocMemory(strlen(pattern)+1);
  strcpy(cur->pattern,pattern);
  strlwr(cur->pattern);

  // add to list
  if (lastPatternEntry)
    lastPatternEntry->next=cur;
  else
    firstPatternEntry=cur;
  lastPatternEntry=cur;
}

bool Debug::SimpleMatch(const char *str, const char *pattern)
{
  __ASSERT(str);
  __ASSERT(pattern);
  while (*str&&*pattern||*pattern=='*')
  {
    if (*pattern=='*')
    {
      pattern++;
      while (*str)
        if (SimpleMatch(str++,pattern))
          return true;
      return *str==*pattern;
    }
    else 
    {
      if (*str >= 'A' && *str <= 'Z')
      {
        if (*str++ + 'a' - 'A' != *pattern++)
          return false;
      }
      else
      {
        if (*str++ != *pattern++)
          return false;
      }
    }
  }

  return *str==*pattern;
}

void Debug::_SetBuildInfo(const char *version,
                         const char *internalVersion,
                         const char *buildDate)
{
  if (version)
  {
    memset(m_version, 0, sizeof(m_version));
    strncpy(m_version,version,sizeof(m_version)-1);
  }
  if (internalVersion)
  {
    memset(m_intVersion, 0, sizeof(m_intVersion));
    strncpy(m_intVersion,internalVersion,sizeof(m_intVersion)-1);
  }
  if (buildDate)
  {
    memset(m_buildDate, 0, sizeof(m_buildDate));
    strncpy(m_buildDate,buildDate,sizeof(m_buildDate)-1);
  }
}

const char *Debug::_GetVersionString(void)
{
  return m_version;
}
const char *Debug::_GetInternalVersionString(void)
{
  return m_intVersion;
}
const char *Debug::_GetDateString(void)
{
  return m_buildDate;
}

void Debug::WriteBuildInfo(void)
{
  operator<<("Version:");
  if (*m_version)
    (*this) << " " << m_version;
  if (*m_intVersion)
    (*this) << " internal " << m_intVersion;
  #if defined(_INTERNAL)
    operator<<(" internal");
  #elif defined(_DEBUG)
    operator<<(" debug");
  #elif defined(_PROFILE)
    operator<<(" profile");
  #else
    operator<<(" release");
  #endif
  if (*m_buildDate)
    (*this) << " build " << m_buildDate;
}

void Debug::EmbedDataIntoCrashDump(unsigned uniqueID, const char* data, unsigned dataSize)
{
  unsigned i;
  for (i = 0; i < DebugExceptionhandler::s_EmbeddedDumpDataSize; i++)
  {
    if (DebugExceptionhandler::s_EmbeddedDumpData[i].m_UniqueID == uniqueID)
      break;
  }

  if (i == DebugExceptionhandler::s_EmbeddedDumpDataSize)
  {
    DebugExceptionhandler::s_EmbeddedDumpDataSize++;
    DebugExceptionhandler::s_EmbeddedDumpData = (DebugExceptionhandler::EmbeddedDumpData*)
      DebugReAllocMemory(DebugExceptionhandler::s_EmbeddedDumpData, sizeof(*DebugExceptionhandler::s_EmbeddedDumpData) * DebugExceptionhandler::s_EmbeddedDumpDataSize);

    DebugExceptionhandler::s_EmbeddedDumpData[i].m_UniqueID = uniqueID;
    DebugExceptionhandler::s_EmbeddedDumpData[i].m_Data = 0;
    DebugExceptionhandler::s_EmbeddedDumpData[i].m_DataSize = 0;
  }

  DebugExceptionhandler::s_EmbeddedDumpData[i].m_Data = (char*)DebugReAllocMemory(DebugExceptionhandler::s_EmbeddedDumpData[i].m_Data, dataSize);
  memcpy(DebugExceptionhandler::s_EmbeddedDumpData[i].m_Data, data, dataSize);
  DebugExceptionhandler::s_EmbeddedDumpData[i].m_DataSize = dataSize;
}

bool Debug::ExecCommand(const char *cmdstart, const char *cmdend)
{
  // split off into command and arguments

  // alloc & copy string
  char *strbuf=(char *)DebugAllocMemory(cmdend-cmdstart+1);
  memcpy(strbuf,cmdstart,cmdend-cmdstart);
  strbuf[cmdend-cmdstart]=0;

  // for simplicity I'm using a fixed size argv array here...
  // if there are more arguments given than we have we're
  // just dropping the excess arguments
  char *p;
  int queueFrame=0;
  for (p=strbuf;*p;++p)
  {
    if (*p!=' '&&*p!='\t'&&(*p<'0'||*p>'9'))
      break;
    if (*p>='0'&&*p<='9')
      queueFrame=queueFrame*10+*p-'0';
  }

  if (*p==':')
  {
    QueueCommand(queueFrame,strbuf);
    return false;
  }

  char *parts[100];
  int numParts=0;
  char *lastNonWhitespace=NULL;
  char *cur=strbuf;
  bool doneCommand=false;

  // regular reply or structured reply?
  DebugIOInterface::StringType reply;
  DebugCmdInterface::CommandMode mode;
  if (*cur=='!')
  {
    cur++;
    reply=DebugIOInterface::StringType::StructuredCmdReply;
    mode=DebugCmdInterface::CommandMode::Structured;
  }
  else
  {
    reply=DebugIOInterface::StringType::CmdReply;
    mode=DebugCmdInterface::CommandMode::Normal;
  }

  for (;;)
  {
    if (!lastNonWhitespace&&(*cur=='\''||*cur=='"'))
    {
      char quote=*cur++;

      if (numParts<sizeof(parts)/sizeof(*parts))
        parts[numParts++]=cur;

      while (*cur&&*cur!=quote)
        ++cur;
      if (*cur)
        *cur++=0;
    }
    else if (*cur==' '||*cur=='\t'||!*cur||*cur==';')
    {
      if (*cur==';')
        *cur=0;
      if (lastNonWhitespace)
      {
        if (numParts<sizeof(parts)/sizeof(*parts))
          parts[numParts++]=lastNonWhitespace;
        lastNonWhitespace=NULL;
        if (*cur)
          *cur++=0;
      }
      else if (*cur)
        ++cur;
      else
        break;
    }
    else
    {
      if (!lastNonWhitespace)
        lastNonWhitespace=cur;
      ++cur;
    }
  }

  if (numParts)
  {
    // part[0] is the command, part[1..numParts] are arguments

    // split off command group (if any)
    char *p=strchr(parts[0],'.');
    if (p&&p-parts[0]<sizeof(curCommandGroup))
    {
      memcpy(curCommandGroup,parts[0],p-parts[0]);
      curCommandGroup[p-parts[0]]=0;
      ++p;
    }
    else
      p=parts[0];

    static int callDepth=0;
    if (!callDepth++)
      StartOutput(reply,"%s.%s",curCommandGroup,p);

    if (mode!=DebugCmdInterface::CommandMode::Structured)
      AddOutput("> ",2);
  
    // repeat current command first
    AddOutput(cmdstart,cmdend-cmdstart);
    AddOutput("\n",1);

    // command group known?
    CmdInterfaceListEntry *curEntry;
    for (curEntry=firstCmdGroup;curEntry;curEntry=curEntry->next)
      if (!strcmp(curCommandGroup,curEntry->group))
        break;
    if (!curEntry)
    {
      // nope, show error message
      (*this) << "Unknown command group " << curCommandGroup;
      *p=0;
    }

    if (*p)
    {
      // must have command...

      // search for a matching command handler
      CmdInterfaceListEntry *curEntry2;
      for (curEntry2=firstCmdGroup;curEntry2;curEntry2=curEntry2->next)
      {
        if (strcmp(curCommandGroup,curEntry2->group))
          continue;

        doneCommand=curEntry2->cmdif->Execute(*this,p,mode,numParts-1,parts+1);
        if (doneCommand&&(strcmp(p,"help")||numParts>1))
          break;
      }

      // display error message if command not found, break away
      if (!curEntry2&&mode==DebugCmdInterface::CommandMode::Normal)
      {
        if (strcmp(p,"help"))
          operator<<("Unknown command");
        else if (numParts>1)
          operator<<("Unknown command, help not available");
      }
    }

    // flush output only if there is already an active I/O class
    if (!--callDepth)
      FlushOutput(false);
  }

  // cleanup
  DebugFreeMemory(strbuf);
  return doneCommand;
}

void Debug::QueueCommand(int frame, char *cmd)
{
  if (m_numQueuedCommands==m_numAllocCommands)
  {
    m_numAllocCommands+=16;
    m_queuedCommands=(QueuedCommand *)DebugReAllocMemory(m_queuedCommands,m_numAllocCommands*sizeof(QueuedCommand));
  }

  unsigned pos;
  for (pos=0;pos<m_numQueuedCommands;++pos)
  {
    if (frame>=m_queuedCommands[pos].frame)
      break;
  }

  if (pos<m_numQueuedCommands)
    memmove(m_queuedCommands+pos+1,m_queuedCommands+pos,(m_numQueuedCommands-pos)*sizeof(QueuedCommand));
  m_queuedCommands[pos].frame=frame;
  m_queuedCommands[pos].command=cmd;
  ++m_numQueuedCommands;
}

bool Debug::_IsWindowed(void)
{
  // use cached result if possible
  if (m_isWindowed)
    return m_isWindowed>0;

  // find main app window
  HWND appHWnd=NULL;
  EnumThreadWindows(GetCurrentThreadId(),EnumThreadWndProc,(LPARAM)&appHWnd);
  if (!appHWnd)
  {
    // couldn't find main window, assume we're windowed anyway
    return true;
  }

  // we assume full screen if WS_CAPTION is not set
  m_isWindowed=-1;
  
  if (GetWindowLong(appHWnd,GWL_STYLE)&WS_CAPTION)
  {
    m_isWindowed = 1;
  }

  RECT r;
  if (GetWindowRect(appHWnd,&r) && r.right - r.left < r.bottom - r.top)
  {
    m_isWindowed = 1;
  }

  return m_isWindowed>0;
}

void Debug::_SetRunningWindowed(bool windowed)
{
  m_isWindowed=windowed?1:-1;
}

//////////////////////////////////////////////////////////////////////////////

// And finally for a little list of C/C++ runtime replacement functions.

// Abort process due to fatal heap error
void __cdecl _heap_abort(void)
{
  DCRASH_RELEASE("Fatal heap error.");
}

void __stl_debug_message(const char * format, ...)
{
  va_list va;
  va_start(va,format);
  char buffer[512];
  _vsnprintf(buffer,sizeof(buffer)-1,format,va);

  DCRASH(buffer);
  va_end(va);
}

void __stl_debug_terminate()
{
}
