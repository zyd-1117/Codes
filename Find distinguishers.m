

for i= 1:65535
    t1=t(i,:);

    pr=t1*t*t*t*t*t;
    
    for m= 1:65535    
        if   pr(1,m)>2*2^(1.585*weight(m)-64)
            fprintf('i=%d,m=%d',i,m);
            va=log2(pr(1,m));
            disp(va);
            ra=pr(1,m)*2^(64-1.585*weight(m));
            disp(ra);
        end


    end
    

end
