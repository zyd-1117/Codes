function sets = generate_sets(A)
    % 初始化存储所有集合的 cell 数组
    sets = cell(1, length(A));
    
    % 遍历数组 A 中的每个元素
    for i = 1:length(A)
        x = A(i);
        
        % 将 x 转换为 4 位二进制（高位补零）
        binary_str = dec2bin(x, 4);
        bits = arrayfun(@(c) str2double(c), binary_str); % 转换为数字数组 [x3, x2, x1, x0]
        
        % 为每一位确定可能的 ai 取值
        a_options = cell(1, 4);
        for j = 1:4
            if bits(j) == 1
                %a_options{j} = [5, 10, 15];
                a_options{j} = [3,5,6,9,10,12,15];
            else
                a_options{j} = 0;
            end
        end
        
        % 生成所有可能的 (a3, a2, a1, a0) 组合
        [a3_grid, a2_grid, a1_grid, a0_grid] = ndgrid(a_options{:});
        a3 = a3_grid(:);
        a2 = a2_grid(:);
        a1 = a1_grid(:);
        a0 = a0_grid(:);
        
        % 计算每个组合的值
        values = a3 * 4096 + a2 * 256 + a1 * 16 + a0;
        
        % 对集合元素进行排序（新增）
        sorted_values = sort(values);
        
        % 存储排序后的当前集合
        sets{i} = sorted_values;
    end
end
