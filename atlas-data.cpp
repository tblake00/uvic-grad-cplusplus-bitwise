#include <iostream>
#include <iomanip>
#include <fstream>
#include <vector>
#include <map>

#include "SpecialData.h"
#include "DecodedDataPacket.h"


void printDataWord( const uint16_t dataWord ){ 
    std::cout << std::hex << std::setw(4) << std::setfill('0') 
              << dataWord 
              << std::dec << "\n"; 
    return;
}


DecodedDataPacket processDataPacket( const char* buffer, 
        const size_t start, const size_t end ){

    // Read header
    uint16_t headerWord = ( ( static_cast<uint8_t>(buffer[start]) << 8 ) | 
                            ( static_cast<uint8_t>(buffer[start+1]) ) );
    
    // Create data packet
    DecodedDataPacket dataPacket( headerWord ); 

    bool encounteredErrorPacket{false};

    for ( size_t i = start+2; i < end; i+=2 ){ 
        uint16_t dataWord = ( ( static_cast<uint8_t>(buffer[i]) << 8 ) | 
                              ( static_cast<uint8_t>(buffer[i+1]) ) );


        if ( dataWord == SpecialData::errorWord ){ 
            encounteredErrorPacket = true;
        }
        
        if ( !encounteredErrorPacket ){ 
            dataPacket.addDataWord( dataWord );
        }
    }

    return dataPacket;      
}



int main( int argc, char** argv ){ 
    // Convert argv to vector of strings
    const std::vector< std::string > cmdArgs{ argv, argv + argc }; 

    std::string inputFileName{""};
    bool debugPrint{false}; 

    for ( size_t i = 1; i < cmdArgs.size(); i++ ){
        if ( cmdArgs[i] == "--debug" ) {
            debugPrint = true;
        }
        if ( cmdArgs[i] == "--input" && i < cmdArgs.size() - 1 ){ 
            inputFileName = argv[i+1];
        }
    }

    // Open file to read as binary file
    std::ifstream inputFile( inputFileName, std::ios::binary );

    if ( !inputFile.good()){ 
        return 1; 
    }
    else { 
        std::cout << "Opened " << inputFileName 
                  << " as binary file" << std::endl;
    }

    
    // Read in blocks of 2 bytes
    constexpr size_t bufferSize = 4096; // Read in standard 4KB blocks
    constexpr size_t packetPadding = 1;

    // Used to collect data word frequency
    std::map< size_t, size_t > dataWordCounter; 

    // Read file in blocks
    char buffer[bufferSize];
    while ( inputFile.read( buffer, bufferSize) || inputFile.gcount() > 0 ) {
        // Check exactly how many bytes were retrieved
        size_t bytesRead = inputFile.gcount(); 
        size_t endOfLastPacket{0};

        for (size_t i = 0; i < bytesRead-1; i++ ) {
            uint16_t dataWord = ( ( static_cast<uint8_t>(buffer[i]) << 8 ) | 
                                  ( static_cast<uint8_t>(buffer[i+1]) ) );           
            if ( dataWord == SpecialData::endOfPacket2 || 
                 dataWord == SpecialData::endOfPacket3 ) {
                endOfLastPacket = i+2; 
            }
            else if ( dataWord == SpecialData::endOfPacket1 ){
                DecodedDataPacket dataPacket = 
                    processDataPacket( buffer, endOfLastPacket+packetPadding, i-2 );

                dataWordCounter[ dataPacket.getNumberOfDataWords() ]++;

                if ( debugPrint ){ 
                    std::cout << dataPacket << std::endl;
                }
                endOfLastPacket = i+2;
            }
        } 
        // If we haven't got a full event packet back track to the last 
        // complete packet 
        inputFile.seekg(-( bytesRead - endOfLastPacket ), std::ios_base::cur);
        endOfLastPacket = 0;
    }

    // Print most frequent number of data words
    std::vector< std::pair< size_t, size_t > > wordFreqList( dataWordCounter.begin(), 
                                                             dataWordCounter.end() );
    std::sort( wordFreqList.begin(), wordFreqList.end(), 
    []( const auto & a, const auto& b ){ 
        return a.second > b.second; 
    } );
   
    std::cout << "\nDistribution of number of data words (top 10):" << std::endl; 
    for ( size_t i = 0; i < 10; i++  ){ 
        std::cout << i+1 << ".\t" 
                  << " words = " << wordFreqList[i].first << "," 
                  << " count = " << wordFreqList[i].second << std::endl;
    }

    return 0;
}
