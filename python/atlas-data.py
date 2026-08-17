

def process_data( input_file='atlas-data-file.txt',
                  output_file='atlas-data-file.bin' ):
    result = [] 
    with open( input_file, 'r' ) as f: 
        lines = f.readlines()
        for i in range(len(lines)): 
            if '[INFO] Message from' in lines[i]:
                result.append( lines[i+1] )
            i += 1
        f.close()

    with open( output_file, 'wb' ) as f:
        for line in result: 
            f.write( bytes.fromhex( line ) )
        f.close()

process_data()