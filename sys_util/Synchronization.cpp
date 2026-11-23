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
#include "Synchronization.h"
#include "debug.h"

SyncObject::~SyncObject()
{
	if (m_handle)
	{
		CloseHandle(m_handle);
		m_handle = 0;
	}
}

bool SyncObject::Lock(unsigned int timeoutMS)
{
	if (!m_handle)
	{
		return false;
	}

	DWORD result = WaitForSingleObject(m_handle, timeoutMS);
	
	switch (result)
	{
	case WAIT_OBJECT_0:
	case WAIT_ABANDONED:
		return true;
	default:
		return false;
	}
}

Mutex::Mutex(InitiallyOwn initiallyOwn, const char *name, LPSECURITY_ATTRIBUTES securityAttributes)
{
	m_handle = CreateMutex(securityAttributes, initiallyOwn == INITIALLY_OWNED, name);
	DASSERT_MSG(m_handle != NULL, "CreateMutex failed, reason code " << GetLastError());
}

bool Mutex::Unlock()
{
	if (m_handle)
	{
		return ReleaseMutex(m_handle) != FALSE;
	}

	return false;
}

SynchronizingEvent::SynchronizingEvent(InitiallyOwn initiallyOwn, ResetType resetType, const char *name, LPSECURITY_ATTRIBUTES securityAttributes)
{
	m_handle = CreateEvent(securityAttributes, resetType == MANUAL_RESET, initiallyOwn == INITIALLY_OWNED, name);
	DASSERT_MSG(m_handle != NULL, "CreateMutex failed, reason code " << GetLastError());
}

bool SynchronizingEvent::SetEvent()
{
	if (m_handle)
	{
		return ::SetEvent(m_handle) != FALSE;
	}

	return false;
}

bool SynchronizingEvent::PulseEvent()
{
	if (m_handle)
	{
		return ::PulseEvent(m_handle) != FALSE;
	}

	return false;
}

bool SynchronizingEvent::ResetEvent()
{
	if (m_handle)
	{
		return ::ResetEvent(m_handle) != FALSE;
	}

	return false;
}

bool SynchronizingEvent::Unlock()
{
	return true;
}

CriticalSection::CriticalSection(InitiallyOwn initiallyOwn)
{
	m_isNotInitialized = false;
	InitializeCriticalSection(&m_windowsCriticalSection);

	if (initiallyOwn == INITIALLY_OWNED && !m_isNotInitialized)
	{
		EnterCriticalSection(&m_windowsCriticalSection);
	}
}

CriticalSection::~CriticalSection()
{
	DeleteCriticalSection(&m_windowsCriticalSection);
	m_isNotInitialized = true;
}

bool CriticalSection::Lock(unsigned int timeoutMS)
{
	if (timeoutMS != 0xffffffff)
	{
		DCRASH("CriticalSections do not accept timeouts when locked. You must use INFINITE timeout with CriticalSections");
		return false;
	}

	NonvirtualLock();
	return true;
}

bool CriticalSection::Unlock()
{
	NonvirtualUnlock();
	return true;
}

SingleSyncObjectLock::SingleSyncObjectLock(SyncObject &object, InitialLock initialLock) : m_object(object), m_isCurrentlyLocked(false)
{
	if (initialLock == INITIALLY_LOCKED)
	{
		Lock();
	}
}

SingleSyncObjectLock::~SingleSyncObjectLock()
{
	if (m_isCurrentlyLocked)
	{
		Unlock();
	}
}

bool SingleSyncObjectLock::Lock(unsigned int timeoutMS)
{
	if (m_isCurrentlyLocked)
	{
		DCRASH("Cannot use the same SingleSyncObjectLock object to lock a synchronization object twice");
		return false;
	}

	m_isCurrentlyLocked = m_object.Lock(timeoutMS);
	return m_isCurrentlyLocked;
}

bool SingleSyncObjectLock::Unlock()
{
	if (m_isCurrentlyLocked)
	{
		m_isCurrentlyLocked = !m_object.Unlock();
	}

	return !m_isCurrentlyLocked;
}

void MultiSyncObjectLock::setUpFirst2Arrays(int objectCount)
{
	m_objectCount = objectCount;

	if (objectCount <= 8)
	{
		m_objectArray = m_preallocatedObjectArray;
		m_isLockedArray = m_preallocatedLockedArray;
	}
	else
	{
		m_heapAllocatedObjectArray.Bind(new SyncObject *[m_objectCount]);
		m_objectArray = m_heapAllocatedObjectArray.GetPtr();
		m_heapAllocatedLockedArray.Bind(new bool[m_objectCount]);
		m_isLockedArray = m_heapAllocatedLockedArray.GetPtr();
	}
}

void MultiSyncObjectLock::setUpHandleArray()
{
	if (m_objectCount <= 8)
	{
		m_handleArray = m_preallocatedHandleArray;
	}
	else
	{
		m_heapAllocatedHandleArray.Bind(new void *[m_objectCount]);
		m_handleArray = m_heapAllocatedHandleArray.GetPtr();
	}

	for (int i = 0; i < m_objectCount; i++)
	{
		void *handle = m_objectArray[i]->getHandle();
		DASSERT_MSG(handle != NULL, "Cannot use MultiSyncObjectLock with SyncObjects with no handles (like CriticalSection)");
		m_handleArray[i] = handle;
	}
}

MultiSyncObjectLock::MultiSyncObjectLock(SyncObject *objectArray[], int arraySize, InitialLock initialLock)
{
	setUpFirst2Arrays(arraySize);

	for (int i = 0; i < arraySize; i++)
	{
		m_objectArray[i] = objectArray[i];
	}

	setUpHandleArray();

	if (initialLock == INITIALLY_LOCKED)
	{
		Lock();
	}
}

MultiSyncObjectLock::MultiSyncObjectLock(const std::vector<SyncObject*> &objectArray, InitialLock initialLock)
{
	setUpFirst2Arrays(objectArray.size());

	for (int i = 0; i < m_objectCount; i++)
	{
		m_objectArray[i] = objectArray[i];
	}

	setUpHandleArray();

	if (initialLock == INITIALLY_LOCKED)
	{
		Lock();
	}
}

MultiSyncObjectLock::~MultiSyncObjectLock()
{
	Unlock();
}

bool MultiSyncObjectLock::Lock(unsigned int timeoutMS, WaitForAll waitForAll, int *lockedItemIndex)
{
	if (lockedItemIndex != 0)
	{
		*lockedItemIndex = 0;
	}

	DWORD result = WaitForMultipleObjects(m_objectCount, m_handleArray, waitForAll == WAIT_FOR_ALL, timeoutMS);

	if (result < (DWORD)m_objectCount)
	{
		if (waitForAll == WAIT_FOR_ALL)
		{
			for (int i = 0; i < m_objectCount; i++)
			{
				m_isLockedArray[i] = true;
			}
		}
		else
		{
			m_isLockedArray[result] = true;

			if (lockedItemIndex != 0)
			{
				*lockedItemIndex = result;
			}
		}

		return true;
	} 
	else
	{
		if (result < WAIT_ABANDONED || result >= WAIT_ABANDONED + m_objectCount)
		{
			return false;
		}
		else
		{
			if (waitForAll == WAIT_FOR_ALL)
			{
				for (int i = 0; i < m_objectCount; i++)
				{
					m_isLockedArray[i] = true;
				}
			}
			else
			{
				m_isLockedArray[result - WAIT_ABANDONED] = true;
	
				if (lockedItemIndex != 0)
				{
					*lockedItemIndex = result - WAIT_ABANDONED;
				}
			}

			return true;
		}
	}
}

bool MultiSyncObjectLock::Unlock()
{
  for (int i = 0; i < m_objectCount; i++)
  {
    if (m_isLockedArray[i])
	{
		m_isLockedArray[i] = !m_objectArray[i]->Unlock();
	}
  }

  return true;
}

bool MultiSyncObjectLock::IsLocked(int itemIndex) const
{
	if (itemIndex < 0 || itemIndex >= m_objectCount)
	{
		DCRASH("Bad index " << itemIndex << " passed to MultiSyncObjectLock::IsLocked");
		return false;
	}

	return m_isLockedArray[itemIndex];
}
