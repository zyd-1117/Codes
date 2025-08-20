function bitWeight = weight(decNumber)
    binaryStr = dec2bin(decNumber);
    
    bitWeight = sum(binaryStr == '1');
end
