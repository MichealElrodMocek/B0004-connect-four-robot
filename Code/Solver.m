classdef Solver
    properties
        nodeCount % Counter of explored nodes
        columnOrder % Column exploration order
    end
    
    methods
        function obj = Solver()
            % Initialize the solver and set up the column order
            obj.nodeCount = 0;
            obj.columnOrder = zeros(1, Position.WIDTH);
            for i = 1:Position.WIDTH
                obj.columnOrder(i) = floor(Position.WIDTH/2 + (1 - 2*(mod(i,2))) * (i + 1) / 2);
            end
        end
        
        function score = solve(obj, P, weak)
            % Solve the Connect4 position using negamax variant of alpha-beta
            obj.nodeCount = 0;
            if weak
                score = obj.negamax(P, -1, 1);
            else
                score = obj.negamax(P, -Position.WIDTH*Position.HEIGHT/2, Position.WIDTH*Position.HEIGHT/2);
            end
        end

        function score = negamax(obj, P, alpha, beta)
            % Base case: if the board is full, it's a draw, return 0
            if P.nbMoves() == Position.HEIGHT * Position.WIDTH
                score = 0;
                return;
            end
            
            % Check if the current player wins (early exit if a win is found)
            for x = 1:Position.WIDTH
                if P.canPlay(x) && P.isWinningMove(x)
                    score = (Position.HEIGHT * Position.WIDTH + 1 - P.nbMoves()) / 2;
                    return;
                end
            end
            
            max = (Position.HEIGHT * Position.WIDTH - 1 - P.nbMoves()) / 2;
            if beta > max
                beta = max;
                if alpha >= beta
                    score = beta; % prune the exploration
                    return;
                end
            end
        
            for x = 1:Position.WIDTH
                if P.canPlay(x)
                    % Simulate the opponent's move
                    tempPos = P; % Make a copy of the position
                    tempPos.play(x); % Apply the move
        
                    % Recursively call negamax on the new position with reversed alpha-beta bounds
                    score = -obj.negamax(tempPos, -beta, -alpha); 
        
                    if score >= beta
                        return;  % prune the exploration
                    end
                    if score > alpha
                        alpha = score;  % Narrow the alpha-beta window
                    end
                end
            end
            score = alpha;  % Return the best score found
        end

        
        function nodeCount = getNodeCount(obj)
            % Get the number of explored nodes
            nodeCount = obj.nodeCount;
        end
    end
end

