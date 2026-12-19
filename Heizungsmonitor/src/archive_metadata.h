#pragma once
#include <cstddef>
#include <cstdint>
#include <new>
#include <type_traits>
#include <utility>

// Small independent allocations avoid vector's contiguous growth peaks.
// Every allocation is fallible; the caller commits a complete snapshot only.
template<class T> class ArchiveList {
    static_assert(std::is_trivially_copyable<T>::value,"Metadata records must not allocate");
    struct Node {T value;Node* next;};
    Node *head=nullptr,*tail=nullptr;size_t count=0;
    bool (*allowAllocation)()=nullptr;
    Node* make(const T& value){
        if(allowAllocation&&!allowAllocation())return nullptr;
        return new(std::nothrow) Node{value,nullptr};
    }
public:
    explicit ArchiveList(bool (*allow)()=nullptr):allowAllocation(allow){}
    ArchiveList(const ArchiveList&)=delete;
    ArchiveList& operator=(const ArchiveList&)=delete;
    ~ArchiveList(){clear();}
    struct Iterator {
        const Node* node;
        const T& operator*()const{return node->value;}
        const T* operator->()const{return &node->value;}
        Iterator& operator++(){node=node->next;return *this;}
        bool operator==(Iterator other)const{return node==other.node;}
        bool operator!=(Iterator other)const{return node!=other.node;}
    };
    Iterator begin()const{return {head};}
    Iterator end()const{return {nullptr};}
    size_t size()const{return count;}
    bool push_back(const T& value){
        auto* n=make(value);if(!n)return false;
        if(tail)tail->next=n;else head=n;tail=n;++count;return true;
    }
    template<class Less> T* ensureSorted(const T& value,Less less){
        Node** link=&head;
        while(*link&&less((*link)->value,value))link=&(*link)->next;
        if(*link&&!less(value,(*link)->value))return &(*link)->value;
        auto* n=make(value);if(!n)return nullptr;
        n->next=*link;*link=n;if(!n->next)tail=n;++count;return &n->value;
    }
    void clear(){while(head){auto* n=head;head=n->next;delete n;}tail=nullptr;count=0;}
    void swap(ArchiveList& other)noexcept{
        std::swap(head,other.head);std::swap(tail,other.tail);std::swap(count,other.count);
    }
};
class ArchiveMap {
    struct Entry {uint32_t first,second;};
    ArchiveList<Entry> entries;
public:
    explicit ArchiveMap(bool (*allow)()=nullptr):entries(allow){}
    auto begin()const{return entries.begin();}
    auto end()const{return entries.end();}
    size_t size()const{return entries.size();}
    auto find(uint32_t key)const{
        for(auto i=begin();i!=end();++i){if(i->first==key)return i;if(i->first>key)break;}return end();
    }
    auto upper_bound(uint32_t key)const{
        for(auto i=begin();i!=end();++i)if(i->first>key)return i;
        return end();
    }
    bool count(uint32_t key)const{return find(key)!=end();}
    uint32_t* ensure(uint32_t key){
        auto* entry=entries.ensureSorted(Entry{key,0},[](const Entry& a,const Entry& b){return a.first<b.first;});
        return entry?&entry->second:nullptr;
    }
    bool set(uint32_t key,uint32_t value){auto* target=ensure(key);if(!target)return false;*target=value;return true;}
    void swap(ArchiveMap& other)noexcept{entries.swap(other.entries);}
};

// Directory snapshots may predate midnight. Refresh the files that can still
// grow before publishing the day list. Only existing files create entries.
template<class FileSize> bool refreshRecentArchiveDays(ArchiveMap& days,uint32_t now,FileSize fileSize){
    if(now<1704067200u)return true;
    const uint32_t today=now/86400u*86400u;
    for(unsigned offset=0;offset<3;++offset){
        const uint32_t day=today-offset*86400u;
        uint32_t bytes=0;
        if(fileSize(day,bytes)&&!days.set(day,bytes))return false;
    }
    return true;
}
