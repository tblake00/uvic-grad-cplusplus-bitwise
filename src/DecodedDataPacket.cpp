#include "DecodedDataPacket.h"
#include <algorithm>
#include <iostream>
#include <iomanip>

DecodedDataPacket::DecodedDataPacket( const uint16_t headerWord ) : 
    m_headerWord( headerWord ){} 

bool DecodedDataPacket::isPhysicsPacket() const { 
    return ( ( m_headerWord >> 12 ) == 0x2 ); 
}

std::vector< int > DecodedDataPacket::getStripNumbers() const { 

    auto transformFn = []( const uint16_t dataWord ){ 
        return static_cast<int>( ( dataWord & 0x7fff ) >> 3 ); 
    };

    std::vector< int > stripNumbers; 

    std::transform( m_dataWords.begin(), m_dataWords.end(), 
                    std::back_inserter( stripNumbers ), transformFn ); 
    
    return stripNumbers; 
}

size_t DecodedDataPacket::getNumberOfDataWords() const { 
    return m_dataWords.size();
}


std::ostream& operator<<( std::ostream& os, const DecodedDataPacket& packet ) {
    os << "Header: "
       << std::hex << std::setw(4) << std::setfill('0') 
       << packet.getHeaderWord()  
       << std::dec;
    
    if ( packet.isPhysicsPacket() ){ 
        os << " [Physics]"; 
    }

    os << " with " 
       << packet.getNumberOfDataWords()  << " data words ( ";

    for ( auto dataWord: packet.getDataWords() ){ 
        os << std::hex << std::setw(4) << std::setfill('0') << dataWord << " ";
    }

    os << std::dec << ")";  
    
    return os;
}