classdef Position < handle
    % Position - A class storing a Connect 4 game state.
    % All functions are relative to the current player to play.
    % Positions with alignments are not supported, as they simplify
    % implementation and solving of non-alignment positions.
    
    properties (Constant)
        WIDTH = 5;  % Width of the board
        HEIGHT = 4; % Height of the board
    end
    
    properties
        board;   % Matrix to represent the board (0: empty, 1: player 1, 2: player 2)
        height;  % Number of stones per column
        moves;   % Number of moves played
    end
    
    methods
        function obj = Position()
            % Constructor - Initializes an empty game board
            obj.board = zeros(Position.WIDTH, Position.HEIGHT);
            obj.height = zeros(1, Position.WIDTH);
            obj.moves = 0;
        end

        function objClone = clone(obj)
            % Creates a deep copy of the current position.
            objClone = Position();
            objClone.board = obj.board;
            objClone.height = obj.height;
            objClone.moves = obj.moves;
        end

        function numMoves = nbMoves(obj)
            % Returns the number of moves played.
            numMoves = obj.moves;
        end
        
        function canPlay = canPlay(obj, col)
            % Indicates whether a column is playable.
            canPlay = obj.height(col) < Position.HEIGHT;
        end
        
        function play(obj, col)
            % Plays a move in a given column.
            obj.board(col, obj.height(col) + 1) = 1 + mod(obj.moves, 2);
            obj.height(col) = obj.height(col) + 1;
            obj.moves = obj.moves + 1;
        end
        
        function numMoves = playSequence(obj, seq)
            % Plays a sequence of moves.
            numMoves = 0;
            for i = 1:length(seq)
                col = seq(i);
                if col < 1 || col > Position.WIDTH || ~obj.canPlay(col) || obj.isWinningMove(col)
                    disp(obj.isWinningMove(col))
                    disp(~obj.canPlay(col))
                    disp(col)
                    return; % Stop on invalid move
                end
                obj.play(col);
                numMoves = numMoves + 1;
            end
        end
        
       function isWinning = isWinningMove(obj, col)
            % Determine the current player
            current_player = mod(obj.moves, 2) + 1;  % Player 1 or 2 based on the number of moves
        
            % Check for vertical alignment (4 in a column)
            if obj.height(col) >= 4 && ...
                    obj.board(col, obj.height(col)) == current_player && ...
                    obj.board(col, obj.height(col)-1) == current_player && ...
                    obj.board(col, obj.height(col)-2) == current_player && ...
                    obj.board(col, obj.height(col)-3) == current_player
                isWinning = true;
                return;
            end
        
            % Check for horizontal and diagonal alignments (4 in a row)
            for dy = -1:1  % Iterate over vertical (dy=0) and diagonal directions (dy=-1 or dy=1)
                for dx = -1:2:1  % Check both directions horizontally and diagonally
                    count = 0;  % Initialize count of continuous stones in the direction
                    x = col;
                    y = obj.height(col) + dx * dy;
        
                    % Check left and right (or diagonally) from the played position
                    while x >= 1 && x <= size(obj.board, 2) && y >= 1 && y <= size(obj.board, 1) && obj.board(y, x) == current_player
                        count = count + 1;
                        x = x + dx;
                        y = y + dy * dx;  % Adjust both x and y based on the direction
        
                        if count >= 4  % If we have found 4 continuous stones, return true
                            isWinning = true;
                            return;
                        end
                    end
                end
            end
        
            % If no winning alignment is found, return false
            isWinning = false;
        end
    end
end