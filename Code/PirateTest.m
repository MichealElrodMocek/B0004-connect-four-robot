% Optimized Connect 4 Solver Implementation
clc
clear
close all

P = Position();  % Initialize a Position object

columnOrder = [3 2 4 1 5];%[4 3 5 2 6 1 7];

move = 3;

while P.canPlay(move)
    P.play(move) 
    disp(flipud(P.board'))
    move = findBestMove(P, columnOrder);
end

function bestCol = findBestMove(P, columnOrder)
    maxScore = Position.WIDTH * Position.HEIGHT / 2;
    alpha = -maxScore; % Initial alpha value
    beta = maxScore;   % Initial beta value

    bestScore = -Inf;  % Initialize the best score
    bestCol = -1;      % Initialize the best column (will be updated)

    % Iterate over columns in the specified column order
    for col = columnOrder
        if P.canPlay(col)
            % Simulate playing the column
            P2 = P.clone(); % Create a new Position object (copy of current position)
            P2.play(col);     % Play the move in column col

            % Call the negamax function
            score = -negamax(P2, -beta, -alpha, columnOrder);

            % Update the best score and column if needed
            if score > bestScore
                bestScore = score;
                bestCol = col;
            end

            % Alpha-beta pruning: update alpha and check for pruning
            alpha = max(alpha, score);
            if alpha >= beta
                break; % Prune the remaining branches
            end
        end
    end

    if bestCol == -1
        error('No valid moves available.');
    end
end


function score = negamax(P, alpha, beta, columnOrder)
    % Check for draw game
    if P.nbMoves() == Position.WIDTH * Position.HEIGHT
        score = 0;
        return;
    end

    % Check if the current player can win in the next move
    for x = 1:Position.WIDTH  % MATLAB uses 1-based indexing
        if P.canPlay(x) && P.isWinningMove(x)
            score = floor((Position.WIDTH * Position.HEIGHT + 1 - P.nbMoves()) / 2) ;
            return;
        end
    end

    % Compute the upper bound of the score (cannot win immediately)
    maxScore = floor((Position.WIDTH * Position.HEIGHT - 1 - P.nbMoves()) / 2);
    if beta > maxScore
        beta = maxScore;  % Reduce beta to the max possible score
        if alpha >= beta
            score = beta; % Prune exploration if the [alpha; beta] window is empty
            return;
        end
    end

    % Explore all possible moves and compute the best score
    for z = 1:Position.WIDTH
        x = columnOrder(z);
        if P.canPlay(x)
            P2 = P.clone();  % Create a copy of the current position (equivalent to `Position P2(P)` in C++)
            P2.play(x);      % Play the move in column x
            
            % Recursively evaluate the position with negamax
            nextScore = -negamax(P2, -beta, -alpha, columnOrder);
            % Prune the search if we find a score >= beta

            if nextScore >= beta
                score = nextScore;
                return;
            end

            % Update alpha if a better score is found
            if nextScore > alpha
                alpha = nextScore;
            end
        end
    end

    % Return the best score found
    score = alpha;
end
