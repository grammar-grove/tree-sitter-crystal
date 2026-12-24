LIMIT = 3
# <- definition.constant

module Zoo
#      ^ definition.module
  abstract class Animal
#                ^ definition.class
    abstract def speak : String
#                ^ definition.method
  end

  struct Cage
#        ^ definition.class
    @tag : String = "a"
#   ^ definition.field
  end

  class Dog < Animal
#       ^ definition.class
#             ^ reference.class
    def speak : String
#       ^ definition.method
      bark(1)
#     ^ reference.call
    end
  end

  enum Diet
#      ^ definition.enum
    Meat
#   ^ definition.constant
  end

  alias Pair = Tuple(Int32, Int32)
#       ^ definition.type

  annotation Tame
#            ^ definition.type
  end
end

def feed(animal)
#   ^ definition.function
  animal.speak
#        ^ reference.call
end

macro define_reader(name)
#     ^ definition.macro
end

lib LibDemo
#   ^ definition.module
  type Session = Void*
#      ^ definition.type

  union Value
#       ^ definition.class
    number : Int64
  end

  fun open(path : UInt8*)
#     ^ definition.function
end
