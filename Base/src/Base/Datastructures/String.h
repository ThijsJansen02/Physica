#pragma once 
#include "Base/utils.h"
#include "Base/Memory.h"
#include <string.h>
#include <stdio.h>

namespace PH::Base {

	//returns the length of the string excluding the nulltermination character
	inline sizeptr stringLength(const char* str) {
		sizeptr strlen = 0;
		while (str[strlen] != 0) {
			strlen++;
		}
		return strlen;
	}

	//returns wheter the first matches str2 till the end of string 2 even if string 2 continues
	inline bool32 stringPartOf(const char* str1, const char* str2) {
		while (*str1 != '\0' && *str2 != '\0') {
			if (*str1 != *str2) {
				return false;
			}
			str1++;
			str2++;
		}

		//if string 1 reached the end it is the same as part of string 2
		return *str1 == '\0';
	}

	//returns wheter the strings are exactly the same
	inline bool32 stringCompare(const char* str1, const char* str2) {
		while (*str1 != 0 && *str2 != 0) {
			if (*str1 != *str2) {
				return false;
			}
			str1++;
			str2++;
		}

		//if both are terminated strings are the same
		return *str1 == *str2;
	}

	inline bool32 stringCompare(const char* str1, const char* str2, sizeptr maxsize) {
		if (maxsize == 0) {
			return false;
		}
		
		while (*str1 != 0 && *str2 != 0) {
			if (maxsize == 0)
			{
				return false;
			}

			if (*str1 != *str2) {
				return false;
			}
			str1++;
			str2++;
			maxsize--;
		}
		return *(str1 - 1) == *(str2 - 1);
	}

	
	inline bool32 stringCompareNcharacters(const char* str1, const char* str2, sizeptr nchars) {
		if (nchars == 0) {
			return true;
		}

		while (*str1 != 0 && *str2 != 0) {
			if (nchars == 0)
			{
				return true;
			}

			if (*str1 != *str2) {
				return false;
			}
			str1++;
			str2++;
			nchars--;
		}
		return *(str1 - 1) == *(str2 - 1);
	}

	//copies string from src to dst and returns the amount of bytes copied including the nulltermination character
	inline sizeptr stringCopy(const char* src, char* dst, sizeptr maxsize) {

		sizeptr _maxsize = maxsize;

		//decrement the maxsize to include the null termination character
		maxsize--;

		while (*src != 0 && maxsize > 0) {
			*dst = *src;
			src++;
			dst++;
			maxsize--;
		}
		*dst = 0;

		return _maxsize - maxsize;
	}

	inline void int16ToStr(int16 val, char* buffer, sizeptr size) {
		sprintf_s(buffer, size, "%d", val);
	}

	inline void stringReplace(char* str, char cmp, char replace) {
		while (*str != '\0') {

			if(*str == cmp) {
				*str = replace;
			}

			str++;
		}
	}

	/// <summary>
	/// a non owning string class
	/// </summary>
	class SubString {
	private:
	public:
		SubString() {
			m_Str = nullptr;
			m_Length = 0;
		}

		static SubString create(const char* str) {
			SubString string;
			string.m_Length = stringLength(str);
			string.m_Str = (char*)str;
			return string;

		}

		static SubString create(const char* str, sizeptr size) {
			SubString string;
			string.m_Length = stringLength(str);
			string.m_Str = (char*)str;
			return string;
		}

		static SubString create(char* str, sizeptr size) {
			SubString string;
			string.m_Length = size;
			string.m_Str = str;
			return string;
		}

		static SubString create(char* str) {
			SubString string;
			string.m_Length = stringLength(str);
			string.m_Str = str;
			return string;
		}

		char operator[](sizeptr index) {
			PH_DEBUG_ASSERT(index < m_Length, "index is higher than the length of the string")
			return m_Str[index];
		}

		//returns a substring from the begining of this to the next entry of character c
		SubString getTill(char c) {

			const char* end = getEndPtr();
			char* str = m_Str;
			while (*str != 0 && str < end) {
				if (*str == c) {
					break;
				}
				str++;
			}
			return SubString::create(m_Str, str - m_Str);
		}

		//returns Substring from the begining of this till the first orrurrance of compstr
		SubString getTill(const char* compstr) {
			char* str = m_Str;
			while (*str != 0) {
				if (stringPartOf(compstr, str)) {
					break;
				}
				str++;
			}
			return SubString::create(m_Str, str - m_Str);
		}

		SubString operator-(uint32 l) {
			SubString copy = *this;
			copy.m_Length -= l;
			return copy;
		}

		/// <summary>
		/// returns the substring till the last found entry of character c
		/// </summary>
		/// <param name="c"></param>
		/// <returns></returns>
		SubString getTillLast(char c) {

			char* str = m_Str;
			char* lastfound = m_Str + m_Length;

			while (*str != 0 && (str - m_Str) < (PH::int64)m_Length) {
				if (*str == c) {
					lastfound = str;
				}
				str++;
			}
			return SubString::create(m_Str, lastfound - m_Str + 1);
		}

		/// <summary>
		/// returns the substring from the last found char c, if no such character is found the return is the whole string
		/// </summary>
		/// <param name="c"></param>
		/// <returns></returns>
		SubString getTillLastExcluding(char c) {

			char* str = m_Str;
			char* lastfound = m_Str + m_Length;

			while (*str != 0 && (str - m_Str) < m_Length) {
				if (*str == c) {
					lastfound = str;
				}
				str++;
			}
			return SubString::create(m_Str, lastfound - m_Str);
		}

		const char* getEndPtr() {
			return m_Str + m_Length;
		}


		/// <summary>
		/// returns the substring from the last found char c, if no such character is found the return is an empty substring
		/// returns from the last found character to the end of the string including the last found character
		/// </summary>
		/// <param name="c"></param>
		/// <returns></returns>
		SubString getFromLast(char c) {
			char* str = m_Str;
			char* lastfound = m_Str + m_Length;

			while (*str != 0 && (str - m_Str) < m_Length) {
				if (*str == c) {
					lastfound = str;
				}
				str++;
			}
			return SubString::create(lastfound, (m_Str + m_Length) - lastfound);
		}

		//returns a substring with the head moved
		SubString moveHead(int64 length) {
			if ((int64)m_Length - length <= 0) {
				length = m_Length;
			}

			SubString result = *this;
			result.m_Str += length;
			result.m_Length -= length;
			return result;
		}

		SubString moveTail(int64 length) {
			SubString result = *this;
			//result.m_Str += length;
			result.m_Length += length;
			return result;
		}

		//returns substring from the position after the first time str occurs in the substring
		SubString getFrom(const char* compstr) {
			char* str = m_Str;
			while (*str != 0 && (str - m_Str) < m_Length) {
				if (stringPartOf(compstr, str)) {
					str += stringLength(compstr);
					break;
				}
				str++;
			}
			return SubString::create(str, (m_Str + m_Length) - str);
		}

		SubString getFrom(char c) {

			char* str = m_Str;
			while (*str != 0 && (str - m_Str) < m_Length) {
				if (*str == c) {
					break;
				}
				str++;
			}
			return SubString::create(str, (m_Str + m_Length) - str);
		}



		bool32 compare(SubString other) {
			sizeptr maxlength = minVal(other.getLength(), this->getLength());
			stringCompare(this->getC_Str(), other.getC_Str(), maxlength);
		}

		bool32 compare(const char* str) {
			stringCompare(this->getC_Str(), str, this->m_Length);
			return false;
		}

		bool32 contains(char other) {
			char* str = this->m_Str;
			
			while (*str != '\0' && (str - this->m_Str) < m_Length) {
				if (*str == other) {
					return true;
				}
				str++;
			}
			return false;
		}

		bool32 contains(const char* other) {
			const char* ptr = this->getC_Str();
			sizeptr cmprlength = stringLength(other);
			while (*ptr != '\0' && (ptr - this->getC_Str()) < this->getLength()) {
				if (stringCompareNcharacters(ptr, other, cmprlength)) {
					return true;
				}
				ptr++;
			}
			return false;
		}

		SubString(const char* str) {
			m_Str = (char*)str;
			m_Length = stringLength(str);
		}

		const sizeptr getLength() const { return m_Length; }
		const char* getC_Str() const { return m_Str; }
		char getChar(sizeptr index) const { return m_Str[index]; }

	protected:
		char* m_Str;
		sizeptr m_Length;
	};

	inline bool32 operator==(SubString left, const char* right) {
		return left.compare(right);
	}

	inline sizeptr minSizeptr(sizeptr l, sizeptr r) {
		return (l < r) ? l : r;
	}

	inline bool32 stringCompare(const Base::SubString& left, const Base::SubString& right) {
		return Base::stringCompare(left.getC_Str(), right.getC_Str());
	}

	inline bool32 subStringCopy(const SubString& substring, char* dst, sizeptr maxsize) {
		sizeptr end = minSizeptr(substring.getLength() + 1, maxsize);
		Base::copyMemory((void*)substring.getC_Str(), (void*)dst, end - 1);
		dst[end] = '\0';
		return true;
	}
	
	template<typename allocator>
	class String {
	public:
		static String create(sizeptr size) {
			String string;
			string.m_Size = size;
			string.m_Str = (char*)allocator::alloc(size);

			Base::setMemoryUint8(string.m_Str, string.m_Size, 0);
			return string;
		}

		static String create(const char* str) {

			String string;
			string.m_Size = stringLength(str) + 1;
			string.m_Str = (char*)allocator::alloc(string.m_Size);
			copyMemory((void*)str, (void*)string.m_Str, string.m_Size);
			string.m_Str[string.m_Size - 1] = '\0';

			return string;
		}

		static String create(SubString str) {
			String string;
			string.m_Size = str.getLength() + 1;
			string.m_Str = (char*)allocator::alloc(string.m_Size);
			copyMemory((void*)str.getC_Str(), (void*)string.m_Str, str.getLength());
			string.m_Str[string.m_Size - 1] = '\0';
			return string;
		}

		static bool32 destroy(String* str) {
			allocator::dealloc((void*)str->m_Str);
			str->m_Str = nullptr;
			str->m_Size = 0;
			return true;
		}

		SubString getSubString() {
			return SubString::create(m_Str, stringLength(m_Str));
		}

		const SubString getSubString() const {
			return SubString::create(m_Str, stringLength(m_Str));
		}

		char operator[](sizeptr index) {
			return m_Str[index];
		}

		//removes character at index
		void remove(sizeptr index) {
			sizeptr newsize = m_Size  - 1;
			char* newstring = (char*)allocator::alloc(newsize);

			copyMemory(m_Str, newstring, index);

			copyMemory(m_Str + index + 1, newstring + index, m_Size - index - 1);

			allocator::dealloc(m_Str);
			m_Str = newstring;
			m_Size = newsize;
		}

		//replaces all characters that match the comperand with the exchange character
		void replace(char comperand, char exchange) {

			char* str = m_Str;
			while (*str != '\0') {
				if (*str == comperand) {
					*str = exchange;
				}
				str++;
			}

		}

		//inserts a character at the given position
		void insert(char character, sizeptr position) {
			sizeptr newsize = m_Size + 1;
			char* newstring = (char*)allocator::alloc(newsize);

			copyMemory(m_Str, newstring, position);

			newstring[position] = character;

			copyMemory(m_Str + position, newstring + position + 1, m_Size - position);

			allocator::dealloc(m_Str);
			m_Str = newstring;
			m_Size = newsize;
		}


		template<typename allocator_ = allocator>
		String getTill(char c) {
			return String<allocator_>::create(getSubString().getTill(c));
		}

		template<typename allocator_ = allocator>
		String getTillLast(char c) {
			return String<allocator_>::create(getSubString().getTillLast(c));
		}

		template<typename allocator_ = allocator>
		String<allocator_> getTillLastExcluding(char c) {
			return String<allocator_>::create(getSubString().getTillLastExcluding(c));
		}

		template<typename allocator_ = allocator>
		String getFromLast(char c) {
			return String<allocator_>::create(getSubString().getFromLast(c));
		}

		template<typename allocator_ = allocator>
		String getFrom(char c) {
			return String<allocator_>::create(getSubString().getFrom(c));
		}

		bool32 compare(const char* str) const {
			return stringCompare(this->m_Str, str);
		}

		String& append(SubString a) {
			sizeptr newsize = m_Size + a.getLength();
			char* newstring = (char*)allocator::alloc(newsize);

			copyMemory((void*)m_Str, (void*)(newstring), m_Size - 1);
			copyMemory((void*)a.getC_Str(), (void*)(newstring + m_Size - 1), a.getLength());

			newstring[newsize - 1] = '\0';
			allocator::dealloc((void*)m_Str);
			m_Str = newstring;
			m_Size = newsize;

			return *this;
		}

		String& append(String a) {
			append(a.getSubString());
			return *this;
		}

		String& appendFront(const char* string) {

			sizeptr al = stringLength(string);
			sizeptr newsize = m_Size + al;

			char* newstring = (char*)allocator::alloc(newsize);

			copyMemory((void*)string, (void*)newstring, al);
			copyMemory((void*)m_Str, (void*)(newstring + al), m_Size);

			allocator::dealloc(m_Str);

			m_Str = newstring;
			m_Size = newsize;

			return *this;
		}

		bool32 isEmpty() {
			return m_Str == nullptr || m_Size == 0;
		}

		bool32 contains(char c) {
			char* strptr = m_Str;

			while (*strptr != '\0') {
				if (*strptr == c) {
					return true;
				}
				strptr++;
			}
			return false;
		}
		
		bool32 contains(const char* str) {
			return this->getSubString().contains(str);
		}

		//returns the size of the string in bytes including the null termination character
		const sizeptr getSize() const { return m_Size; }

		//returns the length of the string in amount of characters
		const sizeptr getLength() const { return m_Size - 1; }
		const char* getC_Str() const { return m_Str; }
		char getChar(sizeptr index) const { return m_Str[index]; }


		void set(const char* str) {
			sizeptr newsize = stringLength(str) + 1;
			if (newsize <= m_Size) {
				copyMemory((void*)str, (void*)m_Str, newsize);
				m_Str[newsize - 1] = '\0';
				return;
			}
			allocator::dealloc((void*)m_Str);
			m_Size = newsize;
			m_Str = (char*)allocator::alloc(newsize);
			copyMemory((void*)str, (void*)m_Str, newsize);
		}

		void set(String other) {
			allocator::dealloc((void*)m_Str);
			*this = other;
		}

		void set(SubString other) {
			allocator::dealloc(m_Str);

			m_Size = other.getLength() + 1;
			m_Str = (char*)allocator::alloc(m_Size);

			copyMemory((void*)other.getC_Str(), m_Str, other.getLength());
			m_Str[m_Size - 1] = '\0';
		}

		char* m_Str;
		sizeptr m_Size;
	};

	template<typename allocator>
	bool32 operator==(const String<allocator>& left, const char* right) {
		return left.compare(right);
	}

	inline bool32 isFilepath(Base::SubString str) {
		return str.contains('.');
	}

	inline bool32 isDirPath(Base::SubString str) {
		return !str.contains('.');
	}

	inline bool32 hasExtension(Base::SubString str) {
		return str.contains('.');
	}

	inline bool32 isAbsolutePath(Base::SubString str) {
		return str[1] == ':';
	}

	//returns the extension of the substring, including the dot
	inline SubString getExtension(Base::SubString str) {
		return str.getFromLast('.');
	}

	template<typename allocator>
	void setExtension(String<allocator>* str, const char* extension) {
		str->replace('\\', '/');

		if (hasExtension(str->getSubString())) {
			str->set(str->getTillLastExcluding('.'));
			str->append(extension);
		}
		else {
			str->append(extension);
		}
	}

	template<typename allocator>
	bool32 MakeRelative(String<allocator>* absolutepath, SubString homedir) {
		
		SubString homedirstr = homedir;
		SubString relpath = absolutepath->getSubString();
		
		while (relpath.getLength() > 0 && homedirstr.getLength() > 0 && relpath[0] == homedirstr[0]) {
			relpath = relpath.moveHead(1);
			homedirstr = homedirstr.moveHead(1);
		}

		if (homedirstr.getLength() > 0) {
			//homedir is not a prefix of the absolutepath
			return false;
		}

		absolutepath->set(relpath);
	}

	//returns the filename of the substring, requires all backward slashes to be replaced by forward slashes
	inline SubString getFileName(SubString filepath) {
		return filepath.getFromLast('/').moveHead(1);
	}

	//returns the filename of the substring, requires all backward slashes to be replaced by forward slashes
	inline SubString getFileNameWithoutExtension(SubString filepath) {
		return filepath.getFromLast('/').getTillLast('.').moveTail(-1);
	}

	template<typename allocator>
	class FilePath {
	public:
		static FilePath create(const char* path) {
			FilePath result{};

			result.m_Str = String<allocator>::create(path);
			result.m_Str.replace('\\', '/');

			return result;
		}

		template<typename allocator_ = allocator>
		String<allocator_> extension() {
			return m_Str. template getFromLast<allocator_>('.');
		}

		void validate() {
			m_Str.replace('\\', '/');
		}

		const char* getC_str() const {
			return m_Str.getC_Str();
		}

		bool32 isAbsolute() const {
			return m_Str.m_Str[1] == ':';
		}

		bool32 makeAbsolute(const char* workingdir) {
			m_Str.appendFront("/").appendFront(workingdir);
			m_Str.replace('\\', '/');
			return true;
		}

		bool32 useBackSlashes() {
			m_Str.replace('/', '\\');
			return true;
		}

		bool32 isFile() {
			return m_Str.contains('.');
		}

		template<typename allocator_ = allocator>
		String<allocator_> getDirectory() {
			return m_Str.getTillLastExcluding<allocator_>('/');
		}

		template<typename allocator_ = allocator> 
		String<allocator_>  getFileName() {
			return String<allocator_>::create(m_Str.getSubString().getFromLast('/').moveHead(1).getTillLast('.') - 1);
		}


		String<allocator> m_Str;
	private:
	};
}