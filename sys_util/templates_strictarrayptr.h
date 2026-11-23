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
#ifndef TEMPLATES_STRICTARRAYPTR_H
#define TEMPLATES_STRICTARRAYPTR_H

template <typename T> class StrictArrayPtr
{
public:
	explicit StrictArrayPtr(T *array = 0) : m_array(array) {}
	~StrictArrayPtr() { delete[](m_array); }

	void Bind(T * array)
	{
		if (array != m_array)
		{
			delete[](m_array);
			m_array = array;
		}
	}

	void Unbind();
	bool IsBound() const;
	
	T *GetPtr() const
	{
		return m_array;
	}

	void Swap(StrictArrayPtr &other);
	T *ReleaseAndReturn();
	T &operator*() const;
	T *operator->() const;
	T &operator[](int index) const;

private:
	T *m_array;
	StrictArrayPtr(StrictArrayPtr const &);
	StrictArrayPtr &operator=(StrictArrayPtr const &);
};

#endif
