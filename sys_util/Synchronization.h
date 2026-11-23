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
#ifndef SYNCRONIZATION_H
#define SYNCRONIZATION_H
#include <windows.h>
#include <vector>
#include "templates_strictarrayptr.h"

class SyncObject
{
public:
	enum InitiallyOwn
	{
		INITIALLY_OWNED,
		INITIALLY_UNOWNED
	};
	virtual bool Lock(unsigned int timeoutMS = 0xffffffff);
	virtual bool Unlock() = 0;
	void* getHandle() { return m_handle; }

protected:
	SyncObject() : m_handle(0) {}
	virtual ~SyncObject();
	void* m_handle;

private:
	SyncObject(const SyncObject &);
	SyncObject &operator=(const SyncObject &);
};

class Mutex : public SyncObject
{
public:
	Mutex(InitiallyOwn initiallyOwn = INITIALLY_UNOWNED, const char *name = 0, LPSECURITY_ATTRIBUTES securityAttributes = 0);
	virtual bool Unlock();
};

class SynchronizingEvent : public SyncObject
{
public:
	enum ResetType
	{
		MANUAL_RESET,
		AUTOMATIC_RESET
	};

	SynchronizingEvent(InitiallyOwn initiallyOwn = INITIALLY_UNOWNED, ResetType resetType = AUTOMATIC_RESET, const char *name = 0, LPSECURITY_ATTRIBUTES securityAttributes = 0);
	bool SetEvent();
	bool PulseEvent();
	bool ResetEvent();
	virtual bool Unlock();
};

class CriticalSection : public SyncObject
{
public:
	CriticalSection(InitiallyOwn initiallyOwn = INITIALLY_UNOWNED);
	virtual ~CriticalSection();
	virtual bool Lock(unsigned int timeoutMS = 0xffffffff);
	virtual bool Unlock();
	
	void NonvirtualLock()
	{
		if (!m_isNotInitialized)
		{
			EnterCriticalSection(&m_windowsCriticalSection);
		}
	}

	void NonvirtualUnlock()
	{
		if (!m_isNotInitialized)
		{
			LeaveCriticalSection(&m_windowsCriticalSection);
		}
	}

private:
	RTL_CRITICAL_SECTION m_windowsCriticalSection;
	enum { CRITICAL_INIT = 0x1234 };
	bool m_isNotInitialized;
};

class SingleSyncObjectLock
{
public:
	enum InitialLock
	{
		INITIALLY_LOCKED,
		INITIALLY_UNLOCKED
	};

	SingleSyncObjectLock(SyncObject &object, InitialLock initialLock);
	~SingleSyncObjectLock();
	bool Lock(unsigned int timeoutMS = 0xffffffff);
	bool Unlock();
	bool IsLocked() const;

private:
	SingleSyncObjectLock(const SingleSyncObjectLock &);
	SingleSyncObjectLock &operator=(const SingleSyncObjectLock &);
	SyncObject &m_object;
	bool m_isCurrentlyLocked;
};

class SingleCriticalSectionLock
{
public:
	enum InitialLock
	{
		INITIALLY_LOCKED,
		INITIALLY_UNLOCKED
	};

	SingleCriticalSectionLock(CriticalSection* object, InitialLock initialLock) : m_object(object), m_isCurrentlyLocked(false)
	{
		if (initialLock == INITIALLY_LOCKED)
		{
			Lock();
		}
	}

	~SingleCriticalSectionLock()
	{
		if (m_isCurrentlyLocked)
		{
			Unlock();
		}
	}

	void Lock()
	{
		m_object->NonvirtualLock();
		m_isCurrentlyLocked = true;
	}

	void Unlock()
	{
		m_object->NonvirtualUnlock();
		m_isCurrentlyLocked = false;

	}

	bool IsLocked() const;

private:
	SingleCriticalSectionLock(const SingleCriticalSectionLock &);
	SingleCriticalSectionLock &operator=(const SingleCriticalSectionLock &);
	CriticalSection *m_object;
	bool m_isCurrentlyLocked;
};

class MultiSyncObjectLock
{
public:
	enum InitialLock
	{
		INITIALLY_LOCKED,
		INITIALLY_UNLOCKED
	};

	enum WaitForAll
	{
		WAIT_FOR_ALL,
		WAIT_FOR_ONE
	};

	MultiSyncObjectLock(SyncObject *objectArray[], int arraySize, InitialLock initialLock);
	MultiSyncObjectLock(const std::vector<SyncObject*> &objectArray, InitialLock initialLock);
	~MultiSyncObjectLock();
	bool Lock(unsigned int timeoutMS = 0xffffffff, WaitForAll waitForAll = WAIT_FOR_ALL, int *lockedItemIndex = 0);
	bool Unlock();
	bool IsLocked(int itemIndex) const;

private:
	MultiSyncObjectLock(const MultiSyncObjectLock &);
	MultiSyncObjectLock &operator=(const MultiSyncObjectLock &);
	void setUpFirst2Arrays(int objectCount);
	void setUpHandleArray();
	void **m_handleArray;
	SyncObject **m_objectArray;
	bool *m_isLockedArray;
	int m_objectCount;

	enum
	{
		PREALLOCATED_COUNT = 8
	};

	void *m_preallocatedHandleArray[PREALLOCATED_COUNT];
	SyncObject *m_preallocatedObjectArray[PREALLOCATED_COUNT];
	bool m_preallocatedLockedArray[PREALLOCATED_COUNT];
	StrictArrayPtr<void *> m_heapAllocatedHandleArray;
	StrictArrayPtr<SyncObject *> m_heapAllocatedObjectArray;
	StrictArrayPtr<bool> m_heapAllocatedLockedArray;
};

#endif
