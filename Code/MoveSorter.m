% Define the MoveSorter class
classdef MoveSorter
    methods
        function sortedMoves = sortMoves(~, position)
            possibleMoves = bitand(position.mask + MoveSorter.bottomMask(), MoveSorter.boardMask());
            sortedMoves = find(possibleMoves); % Efficiently list playable columns
        end
    end
    
    methods (Static)
        function mask = bottomMask()
            mask = uint64(0);
            for col = 0:Position.WIDTH-1
                mask = bitor(mask, bitshift(1, col * (Position.HEIGHT + 1)));
            end
        end
        
        function mask = boardMask()
            mask = MoveSorter.bottomMask() * (bitshift(1, Position.HEIGHT) - 1);
        end
    end
end
