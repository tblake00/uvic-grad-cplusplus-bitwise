#ifndef DECODEDDATAPACKET_H
#define DECODEDDATAPACKET_H

#include <vector>

class DecodedDataPacket { 
public: 
    DecodedDataPacket( const uint16_t headerWord ); 
    
    DecodedDataPacket() = default;

    void setHeaderWord( const uint16_t headerWord ){ 
        m_headerWord = headerWord; 
    }

    void addDataWord( const uint16_t dataWord ) { 
        m_dataWords.push_back( dataWord ); 
    }

    bool isPhysicsPacket() const;

    size_t getNumberOfDataWords() const; 

    std::vector<int> getStripNumbers() const; 

    const std::vector< uint16_t >& getDataWords() const { 
        return m_dataWords; 
    } 

    uint16_t getHeaderWord() const { return m_headerWord; }

private:
    uint16_t m_headerWord;    
    std::vector< uint16_t > m_dataWords;

public:
    friend std::ostream& operator<<(std::ostream& os, const DecodedDataPacket& packet );
};

#endif 