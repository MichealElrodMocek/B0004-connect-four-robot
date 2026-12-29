% Micheal Elrod-Mocek Connect 4 Algorithm Testing
clc
clear
close all

gameState = zeros(6, 7);
gameState(6, 4) = 1;
gameState(5, 4) = -1;
gameState(6, 5) = 1;
gameState(6, 6) = -1;
gameState(5, 5) = 1;
gameState(4, 4) = -1;

[numRows, numCols] = size(gameState);

row = 4;  % Row index of the point
col = 6;  % Column index of the point

diag_slice = diag(gameState, col - row)';
anti_diag_slice = fliplr(diag(fliplr(gameState), (numCols - col + 1) - row)');
% disp(diag_slice)
% disp(anti_diag_slice)

scores = zeros(1, 7);
disp(gameState)

for j = 1:numCols
    if gameState(1,j) == 0
        row = find(gameState(:, j) == 0, 1, 'last');
        slice = gameState(row, :);
        for cols = 1:numCols-3
            if slice(cols) ~= 1 && slice(cols+1) ~= 1 && slice(cols+2) ~= 1 && slice(cols+3) ~= 1
                if cols <= j && j <= cols+3 && slice(j) == 0
                    if row == 6 || gameState(j, row+1) ~= 0
                        scores(j) = scores(j) + (-1 * sum(slice(cols:cols+3))) * 5;
                    end
                end
            end
        end
        
        slice(j) = 1;
        for col = 1:numCols-3
            if slice(col) ~= -1 && slice(col+1) ~= -1 && slice(col+2) ~= -1 && slice(col+3) ~= -1
                scores(j) = scores(j) + sum(slice(col:col+3)) * 5;
            end
        end
    end

end

disp(scores)